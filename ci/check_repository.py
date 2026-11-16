#!/usr/bin/env python3
"""Small, stdlib-only check for local Markdown links and release metadata."""
from pathlib import Path
import re
import sys
from urllib.parse import unquote

root = Path(__file__).resolve().parents[1]
md_files = [root / 'README.md', root / 'CONTRIBUTING.md', root / 'COPYRIGHT.md']
md_files += sorted((root / 'docs').glob('*.md'))
md_files += sorted((root / '.github').glob('*.md'))
files_checked = 0
errors = []
links = 0
for md in md_files:
    if not md.is_file():
        errors.append(f'Missing document: {md.relative_to(root)}')
        continue
    files_checked += 1
    content = md.read_text(encoding='utf-8')
    paths = re.findall(r'!?\[[^\]]*\]\(([^)]+)\)', content)
    paths += re.findall(r'''<img\s+[^>]*src=["']([^"']+)["']''', content)
    for raw in paths:
        url = raw.strip().split(' "', 1)[0].strip('<>')
        if not url or url.startswith(('#', 'http://', 'https://', 'mailto:', 'data:')):
            continue
        target = unquote(url.split('#', 1)[0].split('?', 1)[0])
        if not target:
            continue
        links += 1
        dest = (md.parent / target).resolve()
        if not dest.is_relative_to(root.resolve()):
            errors.append(f'{md.relative_to(root)}: link escapes repo: {url}')
        elif not dest.exists():
            errors.append(f'{md.relative_to(root)}: broken link: {url}')

if (root / 'VERSION').read_text().strip() != '0.1.0':
    errors.append('VERSION must remain 0.1.0')
if not (root / 'assets/branding/Cipher2600_Badge.png').is_file():
    errors.append('Missing release brand image')
if errors:
    print('\n'.join('ERROR: '+issue for issue in errors), file=sys.stderr)
    sys.exit(1)
print(f'PASS: {files_checked} Markdown files, {links} local links, logo and version checked')
