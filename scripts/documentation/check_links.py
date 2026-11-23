#!/usr/bin/env python3
"""Check internal links in the built website/docs and in repository Markdown.

Checks:
  1. Every href/src in website/_site/**/*.html (and site/ if present) that
     points inside the site resolves to an existing file (anchors ignored).
  2. Every relative link in repository Markdown files (*.md outside build
     directories) resolves to an existing file or directory.
External (http/https/mailto) links are listed but not fetched, so the check
works offline and never contacts third parties.

Usage: python scripts/documentation/check_links.py
Exit status 1 if any internal link is broken.
"""

from __future__ import annotations

import re
import sys
from html.parser import HTMLParser
from pathlib import Path
from urllib.parse import unquote, urlparse

REPO = Path(__file__).resolve().parents[2]
SKIP_DIRS = {"build", "site", "_site", ".git", "node_modules", "__pycache__", "generated"}


class LinkParser(HTMLParser):
    def __init__(self) -> None:
        super().__init__()
        self.links: list[str] = []

    def handle_starttag(self, tag, attrs):
        for name, value in attrs:
            if name in ("href", "src") and value:
                self.links.append(value)


def is_external(link: str) -> bool:
    return bool(urlparse(link).scheme) or link.startswith("//")


def check_html(root: Path) -> tuple[int, list[str], set[str]]:
    broken, external, count = [], set(), 0
    for page in root.rglob("*.html"):
        if page.name == "404.html":
            # MkDocs' error page deliberately uses root-absolute links ("/...")
            # that only resolve when served from the deployment root.
            continue
        parser = LinkParser()
        parser.feed(page.read_text(encoding="utf-8", errors="replace"))
        for link in parser.links:
            count += 1
            if is_external(link):
                external.add(link)
                continue
            path = unquote(link.split("#", 1)[0].split("?", 1)[0])
            if not path:
                continue
            target = (page.parent / path).resolve()
            if target.is_dir():
                target = target / "index.html"
            if not target.exists():
                broken.append(f"{page.relative_to(REPO)} -> {link}")
    return count, broken, external


MD_LINK = re.compile(r"(?<!!)\[[^\]]*\]\(([^)\s]+)\)")


def check_markdown() -> tuple[int, list[str]]:
    broken, count = [], 0
    for md in REPO.rglob("*.md"):
        if any(part in SKIP_DIRS for part in md.relative_to(REPO).parts):
            continue
        text = md.read_text(encoding="utf-8", errors="replace")
        text = re.sub(r"```.*?```", "", text, flags=re.S)  # ignore code blocks
        for link in MD_LINK.findall(text):
            count += 1
            if is_external(link) or link.startswith("#") or link.startswith("<"):
                continue
            path = unquote(link.split("#", 1)[0])
            if not (md.parent / path).exists():
                broken.append(f"{md.relative_to(REPO)} -> {link}")
    return count, broken


def main() -> int:
    total_broken = []
    for root in (REPO / "website" / "_site", REPO / "site"):
        if root.exists():
            n, broken, external = check_html(root)
            print(f"{root.relative_to(REPO)}: {n} links, {len(broken)} broken internal, {len(external)} external (not fetched)")
            total_broken += broken
    n, broken = check_markdown()
    print(f"markdown: {n} links, {len(broken)} broken internal")
    total_broken += broken
    for b in total_broken:
        print(f"BROKEN: {b}")
    return 1 if total_broken else 0


if __name__ == "__main__":
    sys.exit(main())
