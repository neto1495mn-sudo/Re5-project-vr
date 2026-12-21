// RE5 Project VR - installer and uninstaller (one program, two modes).
// Installs the prebuilt files packed inside it into the Resident Evil 5 folder, records every file it writes,
// and the uninstaller (kept in the game folder) removes only what was recorded.
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <bcrypt.h>
#include <commctrl.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <tlhelp32.h>

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdarg>
#include <map>
#include <string>
#include <vector>

#include "payload_table.inc"

namespace {

// ---------------------------------------------------------------- texts
bool g_pt = false;
struct Text {
    const wchar_t *pt, *en;
};
const Text kTitle = {L"RE5 Project VR", L"RE5 Project VR"};
const Text kFolder = {L"Pasta do Resident Evil 5:", L"Resident Evil 5 folder:"};
const Text kBrowse = {L"Procurar...", L"Browse..."};
const Text kInstall = {L"Instalar", L"Install"};
const Text kUpdate = {L"Atualizar", L"Update"};
const Text kUninstall = {L"Desinstalar", L"Uninstall"};
const Text kRemoveData = {L"Remover também as minhas configurações", L"Also remove my settings"};
const Text kMem4gb = {L"Liberar 4 GB de memória para o jogo (recomendado)", L"Give the game 4 GB of memory (recommended)"};
const Text kDoneNo4gb = {L"Instalado, mas não consegui liberar os 4 GB de memória do jogo. O resto funciona; a imagem fica menos nítida.",
                         L"Installed, but the 4 GB memory step failed. Everything else works; the picture is less sharp."};
const Text kFoundSteam = {L"Jogo encontrado na Steam. Confira a pasta e clique em Instalar.",
                          L"Game found on Steam. Check the folder and click Install."};
const Text kNotFound = {L"Não achei o jogo na Steam. Clique em Procurar e escolha a pasta onde está o re5dx9.exe.",
                        L"Could not find the game on Steam. Click Browse and pick the folder that holds re5dx9.exe."};
const Text kBadFolder = {L"Essa pasta não tem o re5dx9.exe. Escolha a pasta do jogo.",
                         L"That folder has no re5dx9.exe. Pick the game folder."};
const Text kReady = {L"Pasta do jogo válida. Pronto para instalar.", L"Valid game folder. Ready to install."};
const Text kInstalledVer = {L"Instalado: versão %s.", L"Installed: version %s."};
const Text kRunning = {L"Feche o Resident Evil 5 antes de continuar.", L"Close Resident Evil 5 before continuing."};
const Text kDone = {L"Instalação concluída. Abra o jogo pelo atalho \"RE5 Project VR\" na área de trabalho.",
                    L"Installation finished. Start the game with the \"RE5 Project VR\" shortcut on your desktop."};
const Text kDoneUn = {L"Desinstalado. Os arquivos do jogo não foram tocados.",
                      L"Uninstalled. The game's own files were not touched."};
const Text kFail = {L"Falhou: %s", L"Failed: %s"};
const Text kNotInstalled = {L"Não há instalação nesta pasta.", L"There is no installation in this folder."};

const wchar_t* T(const Text& t) { return g_pt ? t.pt : t.en; }

// ---------------------------------------------------------------- helpers
std::wstring g_logPath;

void Log(const wchar_t* fmt, ...) {
    if (g_logPath.empty()) return;
    wchar_t line[1024];
    va_list ap;
    va_start(ap, fmt);
    _vsnwprintf_s(line, _TRUNCATE, fmt, ap);
    va_end(ap);
    FILE* f = nullptr;
    if (_wfopen_s(&f, g_logPath.c_str(), L"a, ccs=UTF-8") == 0 && f) {
        fwprintf(f, L"%s\n", line);
        fclose(f);
    }
}

std::string ToUtf8(const std::wstring& w) {
    if (w.empty()) return {};
    int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), nullptr, 0, nullptr, nullptr);
    std::string s(n, 0);
    WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), s.data(), n, nullptr, nullptr);
    return s;
}
std::wstring FromUtf8(const std::string& s) {
    if (s.empty()) return {};
    int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0);
    std::wstring w(n, 0);
    MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), w.data(), n);
    return w;
}

std::wstring Join(const std::wstring& a, const std::wstring& b) {
    if (a.empty()) return b;
    std::wstring r = a;
    if (r.back() != L'\\' && r.back() != L'/') r += L'\\';
    return r + b;
}

bool Exists(const std::wstring& p) { return GetFileAttributesW(p.c_str()) != INVALID_FILE_ATTRIBUTES; }

bool ReadAll(const std::wstring& path, std::vector<uint8_t>& out) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER size;
    GetFileSizeEx(h, &size);
    out.resize((size_t)size.QuadPart);
    size_t done = 0;
    while (done < out.size()) {
        DWORD got = 0;
        if (!ReadFile(h, out.data() + done, (DWORD)std::min<size_t>(out.size() - done, 1 << 24), &got, nullptr) || !got) {
            CloseHandle(h);
            return false;
        }
        done += got;
    }
    CloseHandle(h);
    return true;
}

bool EnsureDir(const std::wstring& dir) {
    if (dir.empty() || Exists(dir)) return true;
    return SHCreateDirectoryExW(nullptr, dir.c_str(), nullptr) == ERROR_SUCCESS;
}

std::wstring ParentDir(const std::wstring& p) {
    size_t i = p.find_last_of(L"\\/");
    return i == std::wstring::npos ? std::wstring() : p.substr(0, i);
}

// Writes to a temporary name in the same folder and renames over the target.
bool WriteAtomic(const std::wstring& path, const void* data, size_t size) {
    if (!EnsureDir(ParentDir(path))) return false;
    std::wstring tmp = path + L".re5pvr-tmp";
    HANDLE h = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    const uint8_t* p = static_cast<const uint8_t*>(data);
    size_t done = 0;
    bool ok = true;
    while (done < size) {
        DWORD put = 0;
        if (!WriteFile(h, p + done, (DWORD)std::min<size_t>(size - done, 1 << 24), &put, nullptr) || !put) {
            ok = false;
            break;
        }
        done += put;
    }
    CloseHandle(h);
    if (!ok || !MoveFileExW(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING)) {
        DeleteFileW(tmp.c_str());
        return false;
    }
    return true;
}

std::string Sha256Hex(const uint8_t* data, size_t size) {
    BCRYPT_ALG_HANDLE alg = nullptr;
    BCRYPT_HASH_HANDLE hash = nullptr;
    uint8_t out[32] = {};
    if (BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, nullptr, 0) != 0) return {};
    BCryptCreateHash(alg, &hash, nullptr, 0, nullptr, 0, 0);
    size_t done = 0;
    while (done < size) {
        ULONG n = (ULONG)std::min<size_t>(size - done, 1 << 24);
        BCryptHashData(hash, const_cast<PUCHAR>(data + done), n, 0);
        done += n;
    }
    BCryptFinishHash(hash, out, 32, 0);
    BCryptDestroyHash(hash);
    BCryptCloseAlgorithmProvider(alg, 0);
    static const char* hex = "0123456789abcdef";
    std::string s;
    for (uint8_t b : out) {
        s += hex[b >> 4];
        s += hex[b & 15];
    }
    return s;
}

bool GameRunning() {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return false;
    PROCESSENTRY32W pe = {sizeof(pe)};
    bool found = false;
    for (BOOL ok = Process32FirstW(snap, &pe); ok; ok = Process32NextW(snap, &pe))
        if (_wcsicmp(pe.szExeFile, L"re5dx9.exe") == 0) found = true;
    CloseHandle(snap);
    return found;
}

std::wstring SelfPath() {
    wchar_t buf[MAX_PATH * 2];
    GetModuleFileNameW(nullptr, buf, (DWORD)std::size(buf));
    return buf;
}

bool IsGameFolder(const std::wstring& dir) { return !dir.empty() && Exists(Join(dir, L"re5dx9.exe")); }

// ---------------------------------------------------------------- finding the game on Steam
std::string ReadText(const std::wstring& path) {
    std::vector<uint8_t> d;
    if (!ReadAll(path, d)) return {};
    return std::string(d.begin(), d.end());
}

// Values of every  "key"  "value"  pair with the given key.
std::vector<std::string> VdfValues(const std::string& text, const std::string& key) {
    std::vector<std::string> out;
    const std::string pat = "\"" + key + "\"";
    for (size_t pos = text.find(pat); pos != std::string::npos; pos = text.find(pat, pos + pat.size())) {
        size_t a = text.find('"', pos + pat.size());
        if (a == std::string::npos) break;
        size_t b = a + 1;
        std::string v;
        while (b < text.size() && text[b] != '"') {
            if (text[b] == '\\' && b + 1 < text.size()) ++b;
            v += text[b++];
        }
        out.push_back(v);
    }
    return out;
}

std::wstring FindOnSteam() {
    wchar_t steam[MAX_PATH] = {};
    DWORD size = sizeof(steam);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Valve\\Steam", L"SteamPath", RRF_RT_REG_SZ, nullptr, steam, &size) != ERROR_SUCCESS)
        return {};
    std::vector<std::wstring> libs = {steam};
    for (const std::string& p : VdfValues(ReadText(Join(steam, L"steamapps\\libraryfolders.vdf")), "path"))
        libs.push_back(FromUtf8(p));
    for (const std::wstring& lib : libs) {
        std::wstring apps = Join(lib, L"steamapps");
        std::vector<std::wstring> names;
        for (const std::string& v : VdfValues(ReadText(Join(apps, L"appmanifest_21690.acf")), "installdir"))
            names.push_back(FromUtf8(v));
        names.push_back(L"Resident Evil 5");
        for (const std::wstring& n : names) {
            std::wstring dir = Join(Join(apps, L"common"), n);
            for (wchar_t& c : dir)
                if (c == L'/') c = L'\\';
            if (IsGameFolder(dir)) return dir;
        }
    }
    return {};
}

// ---------------------------------------------------------------- the install record
struct Entry {
    std::wstring rel;
    std::string sha;
    bool backedUp = false;
    bool userdata = false;
};
struct Patch {  // the one change made to the game's own exe: the "4 GB" flag (and the checksum that goes with it)
    bool valid = false;
    unsigned origFlags = 0, origSum = 0, newSum = 0;
};
struct Record {
    Patch patch;
    std::wstring version;
    std::vector<Entry> files;
    std::wstring link;
    bool valid = false;
};

std::wstring DataDir(const std::wstring& game) { return Join(game, L"re5vr"); }   // the mod's own subfolder: pictures, sounds, the install record
std::wstring RecordPath(const std::wstring& game) { return Join(DataDir(game), L"install.dat"); }
std::wstring BackupPath(const std::wstring& game, const std::wstring& rel) { return Join(Join(DataDir(game), L"backup"), rel); }
std::wstring UninstallExe(const std::wstring& game) { return Join(game, L"RE5ProjectVR-Uninstall.exe"); }   // in the game folder itself

std::vector<std::string> Split(const std::string& s, char sep) {
    std::vector<std::string> out;
    size_t a = 0;
    for (;;) {
        size_t b = s.find(sep, a);
        out.push_back(s.substr(a, b == std::string::npos ? b : b - a));
        if (b == std::string::npos) break;
        a = b + 1;
    }
    return out;
}

Record LoadRecord(const std::wstring& game) {
    Record r;
    std::string text = ReadText(RecordPath(game));
    if (text.empty()) return r;
    for (const std::string& line : Split(text, '\n')) {
        std::string l = line;
        if (!l.empty() && l.back() == '\r') l.pop_back();
        std::vector<std::string> f = Split(l, '|');
        if (f.size() >= 2 && f[0] == "v") {
            r.version = FromUtf8(f[1]);
            r.valid = true;
        } else if (f.size() >= 5 && f[0] == "f") {
            r.files.push_back({FromUtf8(f[1]), f[2], f[3] == "1", f[4] == "1"});
        } else if (f.size() >= 2 && f[0] == "l") {
            r.link = FromUtf8(f[1]);
        } else if (f.size() >= 4 && f[0] == "p") {
            r.patch.valid = true;
            r.patch.origFlags = (unsigned)strtoul(f[1].c_str(), nullptr, 10);
            r.patch.origSum = (unsigned)strtoul(f[2].c_str(), nullptr, 10);
            r.patch.newSum = (unsigned)strtoul(f[3].c_str(), nullptr, 10);
        }
    }
    return r;
}

bool SaveRecord(const std::wstring& game, const Record& r) {
    std::string t = "v|" + ToUtf8(r.version) + "\n";
    for (const Entry& e : r.files)
        t += "f|" + ToUtf8(e.rel) + "|" + e.sha + "|" + (e.backedUp ? "1" : "0") + "|" + (e.userdata ? "1" : "0") + "\n";
    if (r.patch.valid)
        t += "p|" + std::to_string(r.patch.origFlags) + "|" + std::to_string(r.patch.origSum) + "|" + std::to_string(r.patch.newSum) + "\n";
    if (!r.link.empty()) t += "l|" + ToUtf8(r.link) + "\n";
    return WriteAtomic(RecordPath(game), t.data(), t.size());
}

// ---------------------------------------------------------------- shortcut and uninstall entry
std::wstring g_desktopOverride;

std::wstring DesktopDir() {
    if (!g_desktopOverride.empty()) return g_desktopOverride;
    PWSTR p = nullptr;
    std::wstring r;
    if (SHGetKnownFolderPath(FOLDERID_Desktop, 0, nullptr, &p) == S_OK) r = p;
    CoTaskMemFree(p);
    return r;
}

bool MakeShortcut(const std::wstring& link, const std::wstring& target, const std::wstring& workDir) {
    IShellLinkW* sl = nullptr;
    if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&sl)))) return false;
    sl->SetPath(target.c_str());
    sl->SetWorkingDirectory(workDir.c_str());
    sl->SetDescription(L"RE5 Project VR");
    sl->SetIconLocation(target.c_str(), 0);
    IPersistFile* pf = nullptr;
    bool ok = false;
    if (SUCCEEDED(sl->QueryInterface(IID_PPV_ARGS(&pf)))) {
        ok = SUCCEEDED(pf->Save(link.c_str(), TRUE));
        pf->Release();
    }
    sl->Release();
    return ok;
}

// The uninstaller is a copy of this program; give that copy the trash-can icon (resource 900 holds the .ico). Best effort: if it
// fails the uninstaller still works, it just keeps the installer's icon.
#pragma pack(push, 2)
struct IcoHeader { WORD reserved, type, count; };
struct IcoEntry { BYTE w, h, colors, reserved; WORD planes, bits; DWORD size, offset; };
struct GrpEntry { BYTE w, h, colors, reserved; WORD planes, bits; DWORD size; WORD id; };
#pragma pack(pop)

bool SetUninstallerIcon(const std::wstring& exe) {
    HRSRC r = FindResourceW(nullptr, MAKEINTRESOURCEW(900), RT_RCDATA);
    if (!r) return false;
    HGLOBAL g = LoadResource(nullptr, r);
    const uint8_t* ico = g ? (const uint8_t*)LockResource(g) : nullptr;
    const DWORD total = SizeofResource(nullptr, r);
    if (!ico || total < sizeof(IcoHeader)) return false;
    const IcoHeader* h = (const IcoHeader*)ico;
    if (h->type != 1 || h->count == 0 || h->count > 16 || total < sizeof(IcoHeader) + h->count * sizeof(IcoEntry)) return false;
    const IcoEntry* e = (const IcoEntry*)(ico + sizeof(IcoHeader));
    std::vector<uint8_t> grp(sizeof(IcoHeader) + h->count * sizeof(GrpEntry));
    IcoHeader* gh = (IcoHeader*)grp.data();
    *gh = *h;
    GrpEntry* ge = (GrpEntry*)(grp.data() + sizeof(IcoHeader));
    HANDLE u = BeginUpdateResourceW(exe.c_str(), FALSE);
    if (!u) return false;
    bool ok = true;
    for (WORD i = 0; i < h->count && ok; ++i) {
        if ((ULONGLONG)e[i].offset + e[i].size > total) { ok = false; break; }
        ge[i] = {e[i].w, e[i].h, e[i].colors, 0, e[i].planes, e[i].bits, e[i].size, (WORD)(300 + i)};
        ok = UpdateResourceW(u, RT_ICON, MAKEINTRESOURCEW(300 + i), MAKELANGID(LANG_NEUTRAL, SUBLANG_NEUTRAL), (void*)(ico + e[i].offset), e[i].size) != 0;
    }
    if (ok) ok = UpdateResourceW(u, RT_GROUP_ICON, MAKEINTRESOURCEW(1), MAKELANGID(LANG_NEUTRAL, SUBLANG_NEUTRAL), grp.data(), (DWORD)grp.size()) != 0;
    return EndUpdateResourceW(u, ok ? FALSE : TRUE) != 0 && ok;
}

const wchar_t* kUninstKey = L"Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\RE5ProjectVR";

void RegisterUninstall(const std::wstring& game) {
    HKEY k = nullptr;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, kUninstKey, 0, nullptr, 0, KEY_WRITE, nullptr, &k, nullptr) != ERROR_SUCCESS) return;
    auto set = [&](const wchar_t* n, const std::wstring& v) {
        RegSetValueExW(k, n, 0, REG_SZ, (const BYTE*)v.c_str(), (DWORD)((v.size() + 1) * sizeof(wchar_t)));
    };
    set(L"DisplayName", L"RE5 Project VR");
    set(L"DisplayVersion", kVersion);
    set(L"Publisher", L"Neto1495");
    set(L"InstallLocation", game);
    set(L"DisplayIcon", UninstallExe(game));
    set(L"UninstallString", L"\"" + UninstallExe(game) + L"\" /uninstall");
    DWORD one = 1;
    RegSetValueExW(k, L"NoModify", 0, REG_DWORD, (const BYTE*)&one, sizeof(one));
    RegSetValueExW(k, L"NoRepair", 0, REG_DWORD, (const BYTE*)&one, sizeof(one));
    RegCloseKey(k);
}

// ---------------------------------------------------------------- install
bool GetPayload(int id, const uint8_t*& data, size_t& size) {
    HRSRC r = FindResourceW(nullptr, MAKEINTRESOURCEW(id), RT_RCDATA);
    if (!r) return false;
    HGLOBAL g = LoadResource(nullptr, r);
    if (!g) return false;
    data = static_cast<const uint8_t*>(LockResource(g));
    size = SizeofResource(nullptr, r);
    return data != nullptr;
}


// ---------------------------------------------------------------- the 4 GB flag
// A 32-bit exe without IMAGE_FILE_LARGE_ADDRESS_AWARE gets only 2 GB of memory. The mod needs more to draw a sharp picture
// (it caps itself to 5 MP otherwise) and the game can run out of memory. The flag is one bit in the PE header, plus the
// header checksum that follows it. The original bytes go into the install record and the whole exe into re5vr\backup.
constexpr WORD kLaaBit = 0x0020;

bool PeFields(const std::vector<uint8_t>& b, size_t& flagsOff, size_t& sumOff) {
    if (b.size() < 0x200 || b[0] != 'M' || b[1] != 'Z') return false;
    const size_t nt = *reinterpret_cast<const uint32_t*>(&b[0x3C]);
    if (nt + 100 > b.size() || memcmp(&b[nt], "PE\0\0", 4) != 0) return false;
    if (*reinterpret_cast<const uint16_t*>(&b[nt + 4]) != 0x014C) return false;   // 32-bit x86 only
    if (*reinterpret_cast<const uint16_t*>(&b[nt + 24]) != 0x010B) return false;  // PE32
    flagsOff = nt + 22;
    sumOff = nt + 88;
    return true;
}

uint32_t PeChecksum(const std::vector<uint8_t>& b, size_t sumOff) {
    uint32_t s = 0;
    const size_t n = b.size();
    for (size_t i = 0; i + 1 < n; i += 2) {
        if (i == sumOff || i == sumOff + 2) continue;
        s += (uint32_t)b[i] | ((uint32_t)b[i + 1] << 8);
        s = (s & 0xFFFF) + (s >> 16);
    }
    if (n & 1) { s += b[n - 1]; s = (s & 0xFFFF) + (s >> 16); }
    s = (s & 0xFFFF) + (s >> 16);
    return s + (uint32_t)n;
}

enum class Laa { NotPe, Already, Needs };

Laa LaaState(const std::wstring& game) {
    HANDLE h = CreateFileW(Join(game, L"re5dx9.exe").c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return Laa::NotPe;
    std::vector<uint8_t> head(4096);
    DWORD got = 0;
    ReadFile(h, head.data(), (DWORD)head.size(), &got, nullptr);
    CloseHandle(h);
    head.resize(got);
    if (head.size() >= 0x200 && head[0] == 'M') {   // PeFields wants the fields, not the whole file: they sit in the first 4 KB
        const size_t nt = *reinterpret_cast<const uint32_t*>(&head[0x3C]);
        if (nt + 100 <= head.size() && memcmp(&head[nt], "PE\0\0", 4) == 0 && *reinterpret_cast<const uint16_t*>(&head[nt + 4]) == 0x014C)
            return (*reinterpret_cast<const uint16_t*>(&head[nt + 22]) & kLaaBit) ? Laa::Already : Laa::Needs;
    }
    return Laa::NotPe;
}

bool ApplyLaa(const std::wstring& game, Patch& out) {
    const std::wstring exe = Join(game, L"re5dx9.exe");
    std::vector<uint8_t> b;
    size_t fo = 0, so = 0;
    if (!ReadAll(exe, b) || !PeFields(b, fo, so)) { Log(L"4 GB: re5dx9.exe is not a 32-bit PE - left alone"); return false; }
    WORD flags = *reinterpret_cast<WORD*>(&b[fo]);
    if (flags & kLaaBit) return true;   // nothing to do, and nothing to undo later
    const uint32_t origSum = *reinterpret_cast<uint32_t*>(&b[so]);
    const std::wstring bak = BackupPath(game, L"re5dx9.exe");
    if (!Exists(bak)) {
        EnsureDir(ParentDir(bak));
        if (!WriteAtomic(bak, b.data(), b.size())) { Log(L"4 GB: cannot write the backup of re5dx9.exe - left alone"); return false; }
    }
    *reinterpret_cast<WORD*>(&b[fo]) = flags | kLaaBit;
    const uint32_t newSum = PeChecksum(b, so);
    *reinterpret_cast<uint32_t*>(&b[so]) = newSum;
    if (!WriteAtomic(exe, b.data(), b.size())) { Log(L"4 GB: cannot write re5dx9.exe"); return false; }
    out.valid = true;
    out.origFlags = flags;
    out.origSum = origSum;
    out.newSum = newSum;
    Log(L"4 GB: flag set in re5dx9.exe (checksum %08X -> %08X)", origSum, newSum);
    return true;
}

// Puts the two original values back, but only on the exe we changed: if Steam has replaced it since, it is not touched.
bool RevertLaa(const std::wstring& game, const Patch& p) {
    if (!p.valid) return true;
    const std::wstring exe = Join(game, L"re5dx9.exe");
    std::vector<uint8_t> b;
    size_t fo = 0, so = 0;
    if (!ReadAll(exe, b) || !PeFields(b, fo, so)) return false;
    if (!(*reinterpret_cast<WORD*>(&b[fo]) & kLaaBit) || *reinterpret_cast<uint32_t*>(&b[so]) != p.newSum) {
        Log(L"4 GB: re5dx9.exe is not the one we changed - left alone");
        return true;
    }
    *reinterpret_cast<WORD*>(&b[fo]) = (WORD)p.origFlags;
    *reinterpret_cast<uint32_t*>(&b[so]) = p.origSum;
    const bool ok = WriteAtomic(exe, b.data(), b.size());
    Log(ok ? L"4 GB: re5dx9.exe put back as it was" : L"4 GB: cannot put re5dx9.exe back");
    return ok;
}

bool g_laaFailed = false;

bool Install(const std::wstring& game, std::wstring& err, bool want4gb = true) {
    if (!IsGameFolder(game)) { err = T(kBadFolder); return false; }
    if (GameRunning()) { err = T(kRunning); return false; }
    Log(L"install into %s", game.c_str());

    Record old = LoadRecord(game);
    std::map<std::wstring, Entry> oldByRel;
    for (const Entry& e : old.files) oldByRel[e.rel] = e;

    Record rec;
    rec.version = kVersion;
    if (!EnsureDir(DataDir(game))) { err = L"cannot create the re5vr folder"; return false; }

    bool ok = true;
    for (const PayloadItem& p : kPayload) {
        const std::wstring rel = p.dest;
        const std::wstring dest = Join(game, rel);
        const uint8_t* data = nullptr;
        size_t size = 0;
        if (!GetPayload(p.id, data, size) || Sha256Hex(data, size) != p.sha) {
            err = L"installer is damaged (" + rel + L")";
            ok = false;
            break;
        }
        auto it = oldByRel.find(rel);
        const bool owned = it != oldByRel.end();
        const bool exists = Exists(dest);

        if (owned && p.preserve && exists) {  // keep the user's own version of a settings file
            rec.files.push_back(it->second);
            oldByRel.erase(it);
            Log(L"kept %s", rel.c_str());
            continue;
        }
        bool backedUp = owned ? it->second.backedUp : false;
        if (exists && !owned) {
            if (p.preserve) { Log(L"left alone (not ours) %s", rel.c_str()); continue; }
            std::wstring bak = BackupPath(game, rel);
            if (!EnsureDir(ParentDir(bak)) || !CopyFileW(dest.c_str(), bak.c_str(), FALSE)) {
                err = L"cannot back up " + rel;
                ok = false;
                break;
            }
            backedUp = true;
            Log(L"backed up %s", rel.c_str());
        }
        if (!WriteAtomic(dest, data, size)) {
            err = L"cannot write " + rel + L" (error " + std::to_wstring(GetLastError()) + L")";
            ok = false;
            break;
        }
        std::vector<uint8_t> check;
        if (!ReadAll(dest, check) || Sha256Hex(check.data(), check.size()) != p.sha) {
            err = L"check failed for " + rel;
            ok = false;
            break;
        }
        rec.files.push_back({rel, p.sha, backedUp, p.userdata});
        if (owned) oldByRel.erase(it);
        Log(L"wrote %s", rel.c_str());
    }

    // files an older version shipped and this one no longer does
    if (ok)
        for (auto& kv : oldByRel) {
            const Entry& e = kv.second;
            std::wstring dest = Join(game, e.rel);
            DeleteFileW(dest.c_str());
            if (e.backedUp) CopyFileW(BackupPath(game, e.rel).c_str(), dest.c_str(), FALSE);
            Log(L"removed old %s", e.rel.c_str());
        }
    else  // keep what was done valid, plus the old entries not yet handled
        for (auto& kv : oldByRel) rec.files.push_back(kv.second);

    if (ok) {
        const std::wstring self = SelfPath();
        const std::wstring un = UninstallExe(game);
        if (_wcsicmp(self.c_str(), un.c_str()) != 0) {
            std::vector<uint8_t> me;
            if (!ReadAll(self, me) || !WriteAtomic(un, me.data(), me.size())) {
                err = L"cannot place the uninstaller";
                ok = false;
            } else if (!SetUninstallerIcon(un)) {
                Log(L"uninstaller icon not changed");
            }
        }
    }
    if (ok && *kLauncher) {
        std::wstring link = Join(DesktopDir(), L"RE5 Project VR.lnk");
        if (MakeShortcut(link, Join(game, kLauncher), game)) rec.link = link;
        else Log(L"shortcut failed");
    } else {
        rec.link = old.link;
    }
    rec.patch = old.patch;
    g_laaFailed = false;
    if (ok) {
        const Laa st = LaaState(game);
        if (want4gb && st == Laa::Needs) {
            Patch np;
            if (ApplyLaa(game, np)) rec.patch = np;
            else g_laaFailed = true;
        } else if (!want4gb && old.patch.valid) {
            RevertLaa(game, old.patch);   // the user turned it off on an update
            rec.patch = Patch();
        } else if (st == Laa::Needs) {
            rec.patch = Patch();          // Steam gave the original exe back and the user did not ask again
        }
    }
    if (!SaveRecord(game, rec)) { err = L"cannot save the install record"; ok = false; }
    if (ok) RegisterUninstall(game);
    Log(ok ? L"install done" : L"install failed: %s", err.c_str());
    return ok;
}

// ---------------------------------------------------------------- uninstall
void RemoveEmptyParents(std::wstring dir, const std::wstring& game) {
    while (dir.size() > game.size() && _wcsnicmp(dir.c_str(), game.c_str(), game.size()) == 0) {
        if (!RemoveDirectoryW(dir.c_str())) break;
        dir = ParentDir(dir);
    }
}

bool DeleteTree(const std::wstring& dir) {  // only ever called on our own re5vr\backup and re5vr\update folders
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW(Join(dir, L"*").c_str(), &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            std::wstring n = fd.cFileName;
            if (n == L"." || n == L"..") continue;
            std::wstring p = Join(dir, n);
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) DeleteTree(p);
            else DeleteFileW(p.c_str());
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    return RemoveDirectoryW(dir.c_str()) != 0;
}

bool Uninstall(const std::wstring& game, bool removeData, std::wstring& err) {
    Record rec = LoadRecord(game);
    if (!rec.valid) { err = T(kNotInstalled); return false; }
    if (GameRunning()) { err = T(kRunning); return false; }
    Log(L"uninstall from %s (remove settings: %d)", game.c_str(), removeData ? 1 : 0);
    if (rec.patch.valid && !RevertLaa(game, rec.patch)) { err = L"cannot put re5dx9.exe back as it was"; return false; }

    for (const Entry& e : rec.files) {
        const std::wstring dest = Join(game, e.rel);
        if (e.userdata && !removeData) { Log(L"kept %s", e.rel.c_str()); continue; }
        if (Exists(dest) && !DeleteFileW(dest.c_str())) { err = L"cannot remove " + e.rel; return false; }
        if (e.backedUp) CopyFileW(BackupPath(game, e.rel).c_str(), dest.c_str(), FALSE);  // put the original back
        RemoveEmptyParents(ParentDir(dest), game);
        Log(L"removed %s%s", e.rel.c_str(), e.backedUp ? L" (original restored)" : L"");
    }
    for (const wchar_t* const* x = kExtras; *x; ++x) {  // logs and reports the mod and DXVK wrote: always removed
        DeleteFileW(Join(game, *x).c_str());
        Log(L"removed extra %s", *x);
    }
    {   // the mod keeps one log per game session in <game>\logs; only its own files go, and the folder if that leaves it empty
        const std::wstring ld = Join(game, L"logs");
        WIN32_FIND_DATAW fd;
        HANDLE h = FindFirstFileW(Join(ld, L"re5vr_*.log").c_str(), &fd);
        if (h != INVALID_HANDLE_VALUE) {
            do { DeleteFileW(Join(ld, fd.cFileName).c_str()); } while (FindNextFileW(h, &fd));
            FindClose(h);
        }
        RemoveDirectoryW(ld.c_str());  // fails, and does nothing, if anything else is in there
    }
    if (removeData)
        for (const wchar_t* const* x = kDataExtras; *x; ++x) {
            DeleteFileW(Join(game, *x).c_str());
            Log(L"removed extra %s", *x);
        }
    if (!rec.link.empty()) DeleteFileW(rec.link.c_str());
    RegDeleteKeyW(HKEY_CURRENT_USER, kUninstKey);

    DeleteTree(BackupPath(game, L""));
    DeleteFileW(RecordPath(game).c_str());
    DeleteTree(Join(DataDir(game), L"update"));  // what the launcher's updater leaves behind
    DeleteFileW(Join(DataDir(game), L"update.log").c_str());
    DeleteFileW(Join(DataDir(game), L"launcher-version.txt").c_str());
    const std::wstring un = UninstallExe(game);
    for (int i = 0; i < 20 && Exists(un); ++i) {  // the uninstaller that launched us may still be closing
        if (!DeleteFileW(un.c_str())) Sleep(250);
    }
    RemoveDirectoryW(DataDir(game).c_str());
    Log(L"uninstall done");
    return true;
}

// When the uninstaller runs from inside the folder it will delete, it first copies itself to %TEMP% and runs from there.
bool RelaunchFromTemp(const std::wstring& game, bool removeData, bool silent) {
    wchar_t tmp[MAX_PATH];
    GetTempPathW(MAX_PATH, tmp);
    std::wstring copy = Join(tmp, L"re5pvr-un-" + std::to_wstring(GetTickCount64()) + L".exe");
    if (!CopyFileW(SelfPath().c_str(), copy.c_str(), FALSE)) return false;
    std::wstring cmd = L"\"" + copy + L"\" /uninstall-run \"/D=" + game + L"\"" + (removeData ? L" /removedata" : L"") +
                       (silent ? L" /S" : L"") + (g_desktopOverride.empty() ? L"" : L" \"/desktop=" + g_desktopOverride + L"\"") +
                       (g_logPath.empty() ? L"" : L" \"/log=" + g_logPath + L"\"");
    STARTUPINFOW si = {sizeof(si)};
    PROCESS_INFORMATION pi = {};
    if (!CreateProcessW(nullptr, cmd.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) return false;
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return true;
}

void DeleteSelfLater() {
    std::wstring cmd = L"cmd.exe /c ping -n 4 127.0.0.1 >nul & del /f /q \"" + SelfPath() + L"\"";
    STARTUPINFOW si = {sizeof(si)};
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    PROCESS_INFORMATION pi = {};
    if (CreateProcessW(nullptr, cmd.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW | DETACHED_PROCESS, nullptr, nullptr, &si, &pi)) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
}

// ---------------------------------------------------------------- window
HWND g_wnd, g_edit, g_status, g_btnInstall, g_btnUninstall, g_chkData, g_btnBrowse, g_chk4gb;
HFONT g_font, g_fontBig;

std::wstring EditPath() {
    wchar_t b[1024] = {};
    GetWindowTextW(g_edit, b, 1024);
    std::wstring s = b;
    while (!s.empty() && (s.back() == L'\\' || s.back() == L'/')) s.pop_back();
    return s;
}

void SetStatus(const std::wstring& s) { SetWindowTextW(g_status, s.c_str()); }

void Refresh() {
    std::wstring dir = EditPath();
    Record r = IsGameFolder(dir) ? LoadRecord(dir) : Record();
    const bool valid = IsGameFolder(dir);
    SetWindowTextW(g_btnInstall, r.valid ? T(kUpdate) : T(kInstall));
    EnableWindow(g_btnInstall, valid);
    EnableWindow(g_btnUninstall, r.valid);
    ShowWindow(g_btnUninstall, r.valid ? SW_SHOW : SW_HIDE);
    ShowWindow(g_chkData, r.valid ? SW_SHOW : SW_HIDE);
    ShowWindow(g_chk4gb, valid ? SW_SHOW : SW_HIDE);
    if (valid) {
        const Laa st = LaaState(dir);
        if (r.patch.valid && st == Laa::Already) { SendMessageW(g_chk4gb, BM_SETCHECK, BST_CHECKED, 0); EnableWindow(g_chk4gb, TRUE); }
        else if (st == Laa::Already) { SendMessageW(g_chk4gb, BM_SETCHECK, BST_CHECKED, 0); EnableWindow(g_chk4gb, FALSE); }  // was already so
        else EnableWindow(g_chk4gb, st == Laa::Needs);
    }
    if (r.valid) {
        wchar_t b[256];
        swprintf_s(b, T(kInstalledVer), r.version.c_str());
        SetStatus(b);
    } else if (valid) {
        SetStatus(T(kReady));
    } else if (!dir.empty()) {
        SetStatus(T(kBadFolder));
    }
}

void Browse() {
    IFileOpenDialog* d = nullptr;
    if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&d)))) return;
    DWORD opts = 0;
    d->GetOptions(&opts);
    d->SetOptions(opts | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM);
    if (SUCCEEDED(d->Show(g_wnd))) {
        IShellItem* it = nullptr;
        if (SUCCEEDED(d->GetResult(&it))) {
            PWSTR p = nullptr;
            if (SUCCEEDED(it->GetDisplayName(SIGDN_FILESYSPATH, &p))) {
                SetWindowTextW(g_edit, p);
                CoTaskMemFree(p);
            }
            it->Release();
        }
    }
    d->Release();
    Refresh();
}

HWND Make(const wchar_t* cls, const wchar_t* text, DWORD style, int x, int y, int w, int h, int id, HFONT font) {
    HWND c = CreateWindowExW(0, cls, text, WS_CHILD | WS_VISIBLE | style, x, y, w, h, g_wnd, (HMENU)(INT_PTR)id, nullptr, nullptr);
    SendMessageW(c, WM_SETFONT, (WPARAM)font, TRUE);
    return c;
}

enum { IDC_EDIT = 1, IDC_BROWSE, IDC_INSTALL, IDC_UNINSTALL, IDC_DATA, IDC_4GB };

LRESULT CALLBACK WndProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
    case WM_CREATE: {
        g_wnd = h;
        NONCLIENTMETRICSW ncm = {sizeof(ncm)};
        SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof(ncm), &ncm, 0);
        g_font = CreateFontIndirectW(&ncm.lfMessageFont);
        LOGFONTW big = ncm.lfMessageFont;
        big.lfHeight = big.lfHeight * 2;
        big.lfWeight = FW_BOLD;
        g_fontBig = CreateFontIndirectW(&big);
        Make(L"STATIC", T(kTitle), 0, 20, 14, 460, 36, 0, g_fontBig);
        Make(L"STATIC", T(kFolder), 0, 20, 62, 460, 20, 0, g_font);
        g_edit = Make(L"EDIT", L"", WS_BORDER | ES_AUTOHSCROLL, 20, 84, 360, 26, IDC_EDIT, g_font);
        g_btnBrowse = Make(L"BUTTON", T(kBrowse), BS_PUSHBUTTON, 388, 83, 92, 28, IDC_BROWSE, g_font);
        g_status = Make(L"STATIC", L"", 0, 20, 124, 460, 44, 0, g_font);
        g_chk4gb = Make(L"BUTTON", T(kMem4gb), BS_AUTOCHECKBOX, 20, 170, 460, 22, IDC_4GB, g_font);
        SendMessageW(g_chk4gb, BM_SETCHECK, BST_CHECKED, 0);
        g_chkData = Make(L"BUTTON", T(kRemoveData), BS_AUTOCHECKBOX, 20, 194, 460, 22, IDC_DATA, g_font);
        SendMessageW(g_chkData, BM_SETCHECK, BST_CHECKED, 0);  // a plain uninstall leaves nothing behind
        g_btnInstall = Make(L"BUTTON", T(kInstall), BS_DEFPUSHBUTTON, 250, 228, 110, 32, IDC_INSTALL, g_font);
        g_btnUninstall = Make(L"BUTTON", T(kUninstall), BS_PUSHBUTTON, 370, 228, 110, 32, IDC_UNINSTALL, g_font);
        std::wstring found = FindOnSteam();
        SetWindowTextW(g_edit, found.c_str());
        Refresh();
        if (!found.empty() && !LoadRecord(found).valid) SetStatus(T(kFoundSteam));
        if (found.empty()) SetStatus(T(kNotFound));
        return 0;
    }
    case WM_COMMAND:
        if (LOWORD(w) == IDC_EDIT && HIWORD(w) == EN_CHANGE) Refresh();
        else if (LOWORD(w) == IDC_BROWSE) Browse();
        else if (LOWORD(w) == IDC_INSTALL) {
            std::wstring err;
            SetCursor(LoadCursor(nullptr, IDC_WAIT));
            bool ok = Install(EditPath(), err, SendMessageW(g_chk4gb, BM_GETCHECK, 0, 0) == BST_CHECKED);
            Refresh();
            if (ok) SetStatus(g_laaFailed ? T(kDoneNo4gb) : T(kDone));
            else {
                wchar_t b[512];
                swprintf_s(b, T(kFail), err.c_str());
                SetStatus(b);
            }
        } else if (LOWORD(w) == IDC_UNINSTALL) {
            const bool data = SendMessageW(g_chkData, BM_GETCHECK, 0, 0) == BST_CHECKED;
            std::wstring game = EditPath();
            const std::wstring me = SelfPath();
            if (_wcsicmp(ParentDir(me).c_str(), game.c_str()) == 0) {  // running from inside the game folder
                if (GameRunning()) { SetStatus(T(kRunning)); return 0; }
                if (RelaunchFromTemp(game, data, false)) DestroyWindow(h);
                return 0;
            }
            std::wstring err;
            bool ok = Uninstall(game, data, err);
            Refresh();
            if (ok) SetStatus(T(kDoneUn));
            else {
                wchar_t b[512];
                swprintf_s(b, T(kFail), err.c_str());
                SetStatus(b);
            }
        }
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

}  // namespace

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, PWSTR, int) {
    g_pt = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_PORTUGUESE;
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    INITCOMMONCONTROLSEX icc = {sizeof(icc), ICC_STANDARD_CLASSES};
    InitCommonControlsEx(&icc);

    bool silent = false, uninstall = false, run = false, removeData = false, want4gb = true;
    std::wstring dir;
    int argc = 0;
    wchar_t** argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    for (int i = 1; i < argc; ++i) {
        std::wstring a = argv[i];
        if (_wcsicmp(a.c_str(), L"/S") == 0) silent = true;
        else if (_wcsicmp(a.c_str(), L"/uninstall") == 0) uninstall = true;
        else if (_wcsicmp(a.c_str(), L"/uninstall-run") == 0) { uninstall = true; run = true; }
        else if (_wcsicmp(a.c_str(), L"/removedata") == 0) removeData = true;
        else if (_wcsicmp(a.c_str(), L"/no4gb") == 0) want4gb = false;
        else if (_wcsnicmp(a.c_str(), L"/D=", 3) == 0) dir = a.substr(3);
        else if (_wcsnicmp(a.c_str(), L"/desktop=", 9) == 0) g_desktopOverride = a.substr(9);
        else if (_wcsnicmp(a.c_str(), L"/log=", 5) == 0) g_logPath = a.substr(5);
    }
    LocalFree(argv);
    if (g_logPath.empty()) {
        wchar_t tmp[MAX_PATH];
        GetTempPathW(MAX_PATH, tmp);
        g_logPath = Join(tmp, L"re5pvr-setup.log");
    }
    while (!dir.empty() && (dir.back() == L'\\' || dir.back() == L'/')) dir.pop_back();

    if (uninstall) {
        // from the command line, or from "Apps > Installed apps"
        if (dir.empty()) {
            std::wstring self = SelfPath();
            dir = ParentDir(self);  // <game>\RE5ProjectVR-Uninstall.exe
            if (run) dir.clear();
        }
        if (dir.empty() || !LoadRecord(dir).valid) return 3;
        const std::wstring me = SelfPath();
        const bool inside = _wcsicmp(ParentDir(me).c_str(), dir.c_str()) == 0;
        if (inside && !run && silent) return RelaunchFromTemp(dir, removeData, true) ? 0 : 1;
        // not silent and not the temp copy: fall through to the window, which has the settings checkbox
        if (run || silent) {
            std::wstring err;
            bool ok = Uninstall(dir, removeData, err);
            if (!silent) MessageBoxW(nullptr, ok ? T(kDoneUn) : err.c_str(), T(kTitle), MB_OK | (ok ? MB_ICONINFORMATION : MB_ICONERROR));
            if (run) DeleteSelfLater();
            return ok ? 0 : 1;
        }
    }

    if (silent) {
        if (dir.empty()) dir = FindOnSteam();
        std::wstring err;
        if (!IsGameFolder(dir)) return 3;
        if (GameRunning()) return 2;
        return Install(dir, err, want4gb) ? 0 : 1;
    }

    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hIcon = LoadIconW(inst, MAKEINTRESOURCEW(1));   // the window and the taskbar show the app icon too
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.lpszClassName = L"RE5ProjectVRSetup";
    RegisterClassW(&wc);
    RECT rc = {0, 0, 500, 278};
    AdjustWindowRect(&rc, WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU, FALSE);
    HWND w = CreateWindowW(wc.lpszClassName, T(kTitle), WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_VISIBLE, CW_USEDEFAULT,
                           CW_USEDEFAULT, rc.right - rc.left, rc.bottom - rc.top, nullptr, nullptr, inst, nullptr);
    if (!w) return 1;
    if (!dir.empty()) {  // /D= given without /S: preselect it
        SetWindowTextW(g_edit, dir.c_str());
        Refresh();
    }
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (!IsDialogMessageW(w, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    return 0;
}
