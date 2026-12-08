import json, re, shutil

p = r'E:\ue5\game_design\code\Tenkaichi\AI_Learning_Notes\Lyra复刻\S00工程骨架\02_LyraGame.Target.cs_参数列表.json'
src = open(p, encoding='utf-8').read()
shutil.copyfile(p, p + '.bak')

out = []
in_str = False
esc = False
i = 0
n = len(src)
while i < n:
    c = src[i]
    if in_str:
        if esc:
            out.append(c)
            esc = False
        elif c == '\\':
            out.append(c)
            esc = True
        elif c == '"':
            out.append(c)
            in_str = False
        elif c == '\r':
            pass
        elif c == '\n':
            out.append('\\n')
        elif c == '\t':
            out.append('\\t')
        else:
            out.append(c)
    else:
        if c == '"':
            in_str = True
        out.append(c)
    i += 1

fixed = ''.join(out)
open(p, 'w', encoding='utf-8', newline='\n').write(fixed)
print('written chars', len(fixed))

try:
    data = json.loads(fixed)
    print('OK items', len(data))
except Exception as e:
    print('ERR', e)
    m = re.search(r'line (\d+) column (\d+)', str(e))
    print(repr(fixed[max(0, (int(m.group(1)) if m else 1) * 60 - 200): (int(m.group(1)) if m else 1) * 60 + 200]) if m else '')