import io
import re
import difflib

T = r'.session_tmps\260d1860-be48-49ff-b56c-2b7063439144'
SRC = r'E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\Executions\LyraDamageExecution'


def strip(s):
    s = re.sub(r'/\*.*?\*/', '', s, flags=re.S)
    s = re.sub(r'//[^\n]*', '', s)
    return [l.strip() for l in s.split('\n') if l.strip()]


for ext, f in (('.h', 'h04.txt'), ('.cpp', 'c04.txt')):
    A = strip(io.open(SRC + ext, encoding='utf-8').read())
    B = strip(io.open(T + '\\' + f, encoding='utf-8').read())
    print(ext, 'src', len(A), 'md', len(B), 'equal', A == B)
    if A != B:
        for d in list(difflib.unified_diff(A, B, 'src', 'md', lineterm='', n=1))[:20]:
            print(d)
    L = io.open(T + '\\' + f, encoding='utf-8').read().split('\n')
    while L and L[-1] == '':
        L.pop()
    cjk = re.compile(r'[\u4e00-\u9fff]')
    miss = []
    for n, l in enumerate(L, 1):
        t = l.strip()
        if not t or t.startswith('//') or t.startswith('/*') or t.startswith('*') or t in ('{', '}', '};'):
            continue
        prev = L[n - 2].strip() if n >= 2 else ''
        if not cjk.search(prev) and not prev.endswith('*/'):
            miss.append((n, t[:60]))
    print('lines', len(L), 'missing', len(miss), miss[:10])