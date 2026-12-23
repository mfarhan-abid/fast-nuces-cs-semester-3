"""Publish the next item from the `queue` branch into the course folders.

Usage: publish_next.py QUEUE_DIR
Each queue item is a numbered folder with message.txt and files/.
.github/queue-position stores the last published number.
"""
import re
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
POSITION = ROOT / ".github" / "queue-position"
COURSES = [
    "computer-organization-and-assembly",
    "data-structures-and-algorithms",
    "discrete-structures",
    "linear-algebra",
]
START, END = "<!-- contents:start -->", "<!-- contents:end -->"


def label(path):
    name = path.name
    for ext in (".asm.txt", path.suffix):
        if name.endswith(ext):
            name = name[: -len(ext)]
            break
    return name.replace("-", " ").capitalize()


def update_contents(course):
    """Rebuild the contents list in a course README from the files present."""
    base = ROOT / course
    groups = {}
    for f in sorted(base.rglob("*"), key=lambda p: [int(x) if x.isdigit() else x for x in re.split(r"(\d+)", p.as_posix())]):
        if f.is_file() and f.name != "README.md" and not f.name.startswith("."):
            groups.setdefault(f.parent.relative_to(base).as_posix(), []).append(f)
    lines = []
    for group, files in groups.items():
        lines += [f"### {group.replace('/', ' / ').replace('-', ' ').capitalize()}", ""]
        lines += [f"- [{label(f)}]({f.relative_to(base).as_posix()})" for f in files] + [""]
    readme = base / "README.md"
    text = readme.read_text()
    block = START + "\n" + "\n".join(lines).rstrip() + "\n" + END
    readme.write_text(re.sub(re.escape(START) + ".*?" + re.escape(END), lambda _: block, text, flags=re.S))


def main():
    done = int(POSITION.read_text()) if POSITION.exists() else 0
    message, left = "", 0
    if len(sys.argv) > 1:
        items = sorted(p for p in Path(sys.argv[1]).iterdir() if p.name.isdigit() and int(p.name) > done)
        if items:
            item, left = items[0], len(items) - 1
            shutil.copytree(item / "files", ROOT, dirs_exist_ok=True)
            POSITION.write_text(f"{int(item.name)}\n")
            message = (item / "message.txt").read_text().strip()
    for course in COURSES:
        update_contents(course)
    print(f"message={message}")
    print(f"left={left}")


if __name__ == "__main__":
    main()
