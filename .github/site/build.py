"""Build the study guide website into _site/.

    pip install markdown-it-py==3.0.0
    python3 .github/site/build.py

Markdown becomes HTML pages, README.md becomes index.html, and PDF and HTML
guides are copied as they are. Links to code open on GitHub.
"""
import html
import posixpath
import re
import shutil
from pathlib import Path

from markdown_it import MarkdownIt

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "_site"
SITE = "https://mfarhan-abid.github.io/fast-nuces-cs-semester-3/"
INDEXNOW_KEY = "79dae93606fec06e21cbef527705829d"  # public by design: proves site ownership to Bing
REPO = "https://github.com/mfarhan-abid/fast-nuces-cs-semester-3"
COURSES = [
    ("data-structures-and-algorithms", "DSA"),
    ("computer-organization-and-assembly", "COAL"),
    ("discrete-structures", "Discrete"),
    ("linear-algebra", "LA"),
]
KATEX = "https://cdn.jsdelivr.net/npm/katex@0.16.11/dist"

PAGE = """<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>{title}</title>
<meta name="description" content="{description}">
<link rel="canonical" href="{url}">
<meta name="google-site-verification" content="XAsVTQXXXI6zTeRUQdXeThxGygn4yYrGKJY8U43GJdI">
<link rel="stylesheet" href="{base}style.css">{math}
</head>
<body>
<header><nav><a class="home" href="{base}index.html">Semester 3 study guide</a>{nav}<a href="{repo}">GitHub</a></nav></header>
<main>
{body}
</main>
</body>
</html>
"""
MATH = """
<link rel="stylesheet" href="%s/katex.min.css" integrity="sha384-nB0miv6/jRmo5UMMR1wu3Gz6NLsoTkbqJghGIsx//Rlm+ZU03BU6SQNC66uf4l5+" crossorigin="anonymous">
<script defer src="%s/katex.min.js" integrity="sha384-7zkQWkzuo3B5mTepMUcHkMB5jZaolc2xDwL6VFqjFALcbeS9Ggm/Yr2r3Dy4lfFg" crossorigin="anonymous"></script>
<script>addEventListener("DOMContentLoaded",()=>document.querySelectorAll(".math").forEach(e=>katex.render(e.textContent,e,{displayMode:e.tagName==="DIV",throwOnError:false})))</script>""" % (KATEX, KATEX)


def slug(text):
    return re.sub(r"[^\w\- ]", "", text.lower()).strip().replace(" ", "-")


def fix_link(href, folder):
    """Point a repository link at the matching page on the site."""
    if re.match(r"[a-z]+:|#|//", href):
        return href
    path, _, anchor = href.partition("#")
    anchor = "#" + anchor if anchor else ""
    target = (folder / path).resolve()
    rel = target.relative_to(ROOT).as_posix()
    if target.is_dir():
        if (target / "README.md").exists():
            return posixpath.join(path, "index.html") + anchor
        return f"{REPO}/tree/main/{rel}"
    if path.endswith("README.md"):
        return path[: -len("README.md")] + "index.html" + anchor
    if path.endswith(".md"):
        return path[:-3] + ".html" + anchor
    if target.suffix in (".pdf", ".html"):
        return href
    return f"{REPO}/blob/main/{rel}{anchor}"


def inline_math(children):
    """GitHub writes inline maths as $`x`$: turn it into a .math span."""
    for before, code, after in zip(children, children[1:], children[2:]):
        if (code.type == "code_inline" and before.type == after.type == "text"
                and before.content.endswith("$") and after.content.startswith("$")):
            before.content, after.content = before.content[:-1], after.content[1:]
            code.type = "html_inline"
            code.content = f'<span class="math">{html.escape(code.content)}</span>'


def render(source):
    md = MarkdownIt("commonmark", {"html": True}).enable(["table", "strikethrough"])
    text = re.sub(r"(?m)^\*\*\[Read it as a website\].*\n\n", "", source.read_text())
    tokens = md.parse(text)
    seen = {}
    for i, t in enumerate(tokens):
        if t.type == "heading_open":
            s = slug("".join(c.content for c in tokens[i + 1].children))
            n = seen.get(s, 0)
            seen[s] = n + 1
            t.attrSet("id", f"{s}-{n}" if n else s)
        elif t.type == "fence" and t.info.strip() == "math":
            t.type, t.content = "html_block", f'<div class="math">{html.escape(t.content)}</div>\n'
        elif t.type == "inline":
            inline_math(t.children)
            for c in t.children:
                if c.type == "link_open":
                    c.attrSet("href", fix_link(c.attrGet("href"), source.parent))
    body = md.renderer.render(tokens, md.options, {})
    body = body.replace("<table>", '<div class="table"><table>').replace("</table>", "</table></div>")
    title = next(("".join(c.content for c in tokens[i + 1].children if c.type != "html_inline")
                  for i, t in enumerate(tokens) if t.type == "heading_open"), source.stem)
    title = re.sub(r"^\d+ — ", "", title)
    if source.parent != ROOT:
        title += " | FAST-NUCES Semester 3 notes"
    course = next((n for c, n in COURSES if c in source.parts), "DSA, COAL, Discrete Structures and Linear Algebra")
    about = f"{title.split(' | ')[0]}. Free {course} notes and practice for FAST-NUCES Karachi BSCS semester 3 students."
    return title, about, body


def page_url(path):
    return SITE + re.sub(r"(^|/)index\.html$", r"\1", path.relative_to(OUT).as_posix())


def main():
    shutil.rmtree(OUT, ignore_errors=True)
    OUT.mkdir()
    shutil.copy(Path(__file__).with_name("style.css"), OUT / "style.css")
    files = [p for p in ROOT.rglob("*") if p.is_file() and not any(
        part.startswith((".", "_")) for part in p.relative_to(ROOT).parts)]
    for f in files:
        rel = f.relative_to(ROOT)
        if f.suffix == ".md":
            dest = OUT / rel.parent / ("index.html" if f.name == "README.md" else f.stem + ".html")
            assert not (dest.name != "index.html" and f.with_suffix(".html").exists()), f"name clash: {rel}"
            title, about, body = render(f)
            base = "../" * (len(rel.parts) - 1)
            nav = "".join(f'<a href="{base}{c}/index.html">{n}</a>' for c, n in COURSES)
            dest.parent.mkdir(parents=True, exist_ok=True)
            dest.write_text(PAGE.format(title=html.escape(title), description=html.escape(about), url=page_url(dest), base=base, nav=nav, repo=REPO, body=body,
                                        math=MATH if 'class="math"' in body else ""))
        elif f.suffix in (".pdf", ".html"):
            (OUT / rel).parent.mkdir(parents=True, exist_ok=True)
            shutil.copy(f, OUT / rel)
    urls = sorted(page_url(p) for p in OUT.rglob("*") if p.suffix in (".html", ".pdf"))
    (OUT / "sitemap.xml").write_text(
        '<?xml version="1.0" encoding="UTF-8"?>\n<urlset xmlns="http://www.sitemaps.org/schemas/sitemap/0.9">\n'
        + "".join(f"<url><loc>{html.escape(u)}</loc></url>\n" for u in urls) + "</urlset>\n")
    (OUT / f"{INDEXNOW_KEY}.txt").write_text(INDEXNOW_KEY)
    print(sum(1 for p in OUT.rglob("*") if p.is_file()), "files in _site")


if __name__ == "__main__":
    main()
