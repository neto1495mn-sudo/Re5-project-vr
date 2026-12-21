# Builds the folder to upload as a GitHub release: the update files plus files.json (name, SHA-256, size).
# It publishes nothing. Usage:  python tools/make_release.py v0.9.1 [--allow-dev]
# Reads payload.json and takes the files the launcher is allowed to update. Refuses a d3d9.dll that still carries
# development traces (build path, log file name) unless --allow-dev is given (for private tests only).
import hashlib, json, os, re, shutil, sys

root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
args = [a for a in sys.argv[1:] if not a.startswith('--')]
allow_dev = '--allow-dev' in sys.argv
if len(args) != 1 or not re.fullmatch(r'v\d+\.\d+\.\d+', args[0]):
    sys.exit('usage: python tools/make_release.py vX.Y.Z [--allow-dev]')
tag = args[0]

FIXED = {'d3d9.dll', 'dxvk_d3d9.dll', 'openxr_loader.dll', 'dxvk.conf'}
NEVER = {'re5vr_inv_icons.png'}  # game art that must not be redistributed

def allowed(name):  # same rule as the launcher
    if name in NEVER:
        return False
    if name in FIXED:
        return True
    return name.startswith('re5vr_') and name.rsplit('.', 1)[-1] in ('png', 'wav', 'txt') and re.fullmatch(r'[A-Za-z0-9_.-]+', name) is not None

cfg = json.load(open(os.path.join(root, 'payload.json'), encoding='utf-8'))
out = os.path.join(root, 'release', tag)
shutil.rmtree(out, ignore_errors=True)
os.makedirs(out)
files, skipped = [], []
for f in cfg['files']:
    name = f['dest']
    if name.startswith('re5vr\\'):  # pictures and sounds live in the re5vr subfolder; the release asset has the plain name
        name = name[len('re5vr\\'):]
    if f.get('preserve') or f.get('userdata') or not allowed(name):
        skipped.append(name)
        continue
    src = os.path.join(root, f['src'])
    if not os.path.isfile(src):
        sys.exit('missing payload file: ' + f['src'])
    data = open(src, 'rb').read()
    if name == 'd3d9.dll':
        bad = [m.decode() for m in (b'.pdb', b'Projetos', b're5vr.log', b'RE5VR_DEV') if m in data]
        if bad and not allow_dev:
            sys.exit('d3d9.dll still has development traces %s. Use the clean public build, or --allow-dev for a private test.' % bad)
    shutil.copyfile(src, os.path.join(out, name))
    files.append({'name': name, 'sha256': hashlib.sha256(data).hexdigest(), 'size': len(data)})
json.dump({'version': tag, 'files': files}, open(os.path.join(out, 'files.json'), 'w'), indent=2)
open(os.path.join(out, 'SHA256SUMS.txt'), 'w').write(''.join('%s  %s\n' % (f['sha256'], f['name']) for f in files))
print('release folder:', out)
for f in files:
    print('  %-32s %10d  %s' % (f['name'], f['size'], f['sha256'][:16]))
print('skipped (not updated by the launcher):', ', '.join(skipped) or '-')
print('Upload files.json and every file above as assets of release', tag, '- nothing was published.')
