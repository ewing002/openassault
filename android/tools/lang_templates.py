"""The lists of texts the Android launcher saves for translators (the PC launcher makes its own): lang_template.txt (the launcher's
texts: the strings of the Java sources that lang/hu.txt translates) and lang_template_game.txt (the port's own texts in the game,
lang::portStrings() in src/core/lang.cpp). Usage: lang_templates.py <output folder>"""
import glob
import os
import re
import sys

A = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))     # android
R = os.path.dirname(A)
out = sys.argv[1]


def write(name, kind, keys):
    with open(os.path.join(out, name), 'w', encoding='utf-8', newline='\r\n') as f:
        f.write('# texts: %s\n# Write the translations after the arrows, save it as UTF-8, name it after the language (de-%s.txt, fr-%s.txt ...)\n'
                '# and load it with the launcher\'s button. A line without a translation stays English.\nlanguage => \n\n' % (kind, kind, kind))
        for k in dict.fromkeys(keys):
            f.write(k + ' => \n')


translated = [l.split('=>')[0].strip() for l in open(os.path.join(R, 'lang', 'hu.txt'), encoding='utf-8') if '=>' in l and l[0] != '#']
src = ''.join(open(f, encoding='utf-8').read() for f in glob.glob(os.path.join(A, 'app', 'java', '**', '*.java'), recursive=True))
write('lang_template.txt', 'launcher', [s for s in re.findall(r'"((?:[^"\\]|\\.)*)"', src) if s in translated])
c = open(os.path.join(R, 'src', 'core', 'lang.cpp'), encoding='utf-8').read()
body = c[c.index('const std::vector<std::string>& portStrings()'):]
body = body[:body.index('return v;')]
write('lang_template_game.txt', 'game', re.findall(r'"((?:[^"\\]|\\.)*)"', body))
