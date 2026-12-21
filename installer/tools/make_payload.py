# Reads payload.json and writes build/payload.rc + build/payload_table.inc.
# The files under payload/ are packed into the installer as resources.
import hashlib, json, os, sys

root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
cfg = json.load(open(os.path.join(root, 'payload.json'), encoding='utf-8'))
out = os.path.join(root, 'build')
os.makedirs(out, exist_ok=True)

rc, inc = [], []
for i, f in enumerate(cfg['files']):
    path = os.path.join(root, f['src'])
    if not os.path.isfile(path):
        sys.exit('missing payload file: ' + f['src'])
    data = open(path, 'rb').read()
    rid = 100 + i
    rc.append('%d RCDATA "%s"' % (rid, path.replace('\\', '/')))
    inc.append('    {%d, L"%s", "%s", %s, %s},' % (
        rid, f['dest'].replace('\\', '\\\\'), hashlib.sha256(data).hexdigest(),
        'true' if f.get('preserve') else 'false', 'true' if f.get('userdata') else 'false'))

open(os.path.join(out, 'payload.rc'), 'w').write('\n'.join(rc) + '\n')
extras = ', '.join('L"%s"' % e for e in cfg.get('extras', []))
dextras = ', '.join('L"%s"' % e for e in cfg.get('dataextras', []))
open(os.path.join(out, 'payload_table.inc'), 'w').write(
    'constexpr const wchar_t* kVersion = L"%s";\n'
    'constexpr const wchar_t* kLauncher = L"%s";\n'
    'constexpr const wchar_t* kExtras[] = {%s%s};\n'
    'constexpr const wchar_t* kDataExtras[] = {%s%s};\n'
    'struct PayloadItem { int id; const wchar_t* dest; const char* sha; bool preserve; bool userdata; };\n'
    'constexpr PayloadItem kPayload[] = {\n%s\n};\n' % (
        cfg['version'], cfg.get('launcher', ''), extras, ', nullptr' if extras else 'nullptr', dextras, ', nullptr' if dextras else 'nullptr', '\n'.join(inc)))
print('payload ok:', len(cfg['files']), 'files')
