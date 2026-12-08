import json, sys, io

p = r'E:\ue5\game_design\code\Tenkaichi\AI_Learning_Notes\Lyra复刻\S00工程骨架\02_LyraGame.Target.cs_参数列表.json'
s = open(p, encoding='utf-8').read()
print('chars', len(s), 'lines', s.count('\n') + 1)
try:
    data = json.loads(s)
    print('OK items', len(data))
except Exception as e:
    print('ERR', e)
    ln = None
    txt = str(e)
    import re
    m = re.search(r'line (\d+)', txt)
    if m:
        ln = int(m.group(1))
        lines = s.split('\n')
        for i in range(max(1, ln - 3), min(len(lines), ln + 2) + 1):
            print(i, '|', lines[i - 1])