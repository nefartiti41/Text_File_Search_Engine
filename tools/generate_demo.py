"""Create a reproducible 100-document demo; never overwrite existing files."""
from pathlib import Path

folder = Path(__file__).resolve().parents[1] / 'demo100'
folder.mkdir(exist_ok=True)
for number in range(1, 101):
    path = folder / f'document_{number:03}.txt'
    text = f'Document number {number}. Learning algorithms is fun.\n'
    if number % 2 == 0:
        text += 'A search engine uses an inverted index.\n'
    if number % 5 == 0:
        text += 'A search engine can rank documents.\n'
    if not path.exists():
        path.write_text(text, encoding='utf-8')
print(f'100 demo filenames prepared in {folder}. Existing files were preserved.')
print('For freshly generated files, phrase search: search engine')
print('Expected: 60 matching documents, 70 phrase occurrences.')
