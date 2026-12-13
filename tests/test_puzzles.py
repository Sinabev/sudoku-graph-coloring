import subprocess
from pathlib import Path
for name in ('example', 'hard'):
    path = Path('data') / (name + '.txt')
    given = list(map(int, path.read_text().split()))
    result = subprocess.run(['./sudoku', str(path)], capture_output=True, text=True, timeout=30, check=True)
    board = list(map(int, result.stdout.split()))
    assert len(board) == 81
    assert all(not a or a == b for a,b in zip(given,board))
    digits = set(range(1,10))
    for i in range(9):
        assert set(board[9*i:9*i+9]) == digits
        assert set(board[i::9]) == digits
        r,c = divmod(i,3)
        assert {board[9*(3*r+j)+3*c+k] for j in range(3) for k in range(3)} == digits
for name, code in [('conflicting',2), ('unsatisfiable',1)]:
    result = subprocess.run(['./sudoku', 'data/'+name+'.txt'], capture_output=True, timeout=30)
    assert result.returncode == code, (name,result.returncode)
print('Two valid puzzles, conflicting clues and unsatisfiable puzzle passed.')
