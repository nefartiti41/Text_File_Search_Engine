"""End-to-end search checks. Run from the project root after compiling."""
import random
import re
import subprocess
import tempfile
from pathlib import Path

root = Path(__file__).resolve().parents[1]
program = root / 'search_engine'


def run(folder, commands):
    result = subprocess.run([str(program), str(folder)], input=commands,
                            text=True, capture_output=True, check=True)
    return result.stdout


out = run(root / 'data', '1\nsearch engine\n2\nmissing music\n3\nSEARCH, ENGINE!\n4\nsearch engine\n0\n')
assert out.count('3 matching documents') == 2, out
assert '1 matching documents' in out, out
assert '05_music.txt | score: 5' in out, out
assert '[search engine]' in out, out
assert out.count('Results agree: yes') == 3, out
assert 'Results agree: NO' not in out, out
for name in ('Naive', 'KMP', 'Rabin-Karp'):
    assert f'{name}: 4 occurrences' in out, out

with tempfile.TemporaryDirectory() as temporary:
    folder = Path(temporary)
    (folder / 'first.txt').write_text('Cat cat dog. A a a! search-engine.')
    (folder / 'second.txt').write_text('Dog dog fish. Research engines.')
    (folder / 'empty.txt').write_text('')
    (folder / 'ignored.csv').write_text('cat')
    (folder / 'nested').mkdir()
    (folder / 'nested' / 'ignored.txt').write_text('cat')
    commands = '1\ncat cat\n2\nmissing cat\n3\na a\n3\nsearch engine\n3\nresearch engine\n1\n!!!\n9\n0\n'
    out = run(folder, commands)
    assert 'Indexed 3 documents' in out, out
    assert out.count('first.txt | score: 2') == 3, out
    assert 'first.txt | score: 1' in out, out
    assert '0 matching documents' in out, out
    assert 'Enter at least one word.' in out, out
    assert 'Choose 0, 1, 2, 3, or 4.' in out, out
    assert out.count('Results agree: yes') == 5, out
    # Independent oracle checks ranking, scores, boundaries and query modes.
    random.seed(42)
    vocabulary = ['alpha', 'beta', 'gamma', 'delta']
    documents = []
    for file in folder.glob('*.txt'):
        file.unlink()
    for number in range(20):
        tokens = random.choices(vocabulary, k=random.randrange(30))
        documents.append(tokens)
        (folder / f'{number:02}.txt').write_text(', '.join(tokens).upper())
    for _ in range(70):
        terms = random.choices(vocabulary + ['missing'], k=random.randint(1, 4))
        mode = random.randint(1, 3)
        expected = []
        for number, tokens in enumerate(documents):
            if mode == 3:
                score = sum(tokens[i:i + len(terms)] == terms
                            for i in range(len(tokens) - len(terms) + 1))
            else:
                counts = [tokens.count(term) for term in set(terms)]
                score = sum(counts) if mode == 2 or all(counts) else 0
            if score:
                expected.append((number, score))
        expected.sort(key=lambda item: (-item[1], item[0]))
        out = run(folder, f'{mode}\n{" ".join(terms)}\n0\n')
        actual = [(int(number), int(score)) for number, score in
                  re.findall(r'(\d{2})\.txt \| score: (\d+)', out)]
        assert actual == expected, (terms, mode, actual, expected)
        assert 'Results agree: yes' in out, out
    # Valid empty folders and missing folders have distinct outcomes.
    empty = folder / 'empty'
    empty.mkdir()
    assert 'Add .txt files' in run(empty, '')
    result = subprocess.run([str(program), str(folder / 'absent')], capture_output=True, text=True)
    assert result.returncode == 1 and 'Cannot open folder' in result.stderr
print('Search integration checks passed, including 70 independent query comparisons.')
