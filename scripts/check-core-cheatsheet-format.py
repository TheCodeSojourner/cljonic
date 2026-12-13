#!/usr/bin/env python3
"""Verify Markdown structure in cljonic-core.hpp's Core_Cheatsheet block."""

from __future__ import annotations

import argparse
import re
from pathlib import Path


ANCHOR = r"\anchor Core_Cheatsheet"
COMMENT_LINE = re.compile(r"^\s*\* ?(.*)$")
REFERENCE = re.compile(r'\\ref\s+\S+\s+"([^"]+)"')


def validate_list_item(line_number: int, text: str) -> list[str]:
    names = [name.strip() for name in REFERENCE.sub(r"\1", text).split(",")]
    keys = names
    errors = []
    if any(not key or key[0] != keys[0][0] for key in keys):
        errors.append(f"line {line_number}: list item names must start with the same letter")
    def canonical_key(key: str) -> str:
        if key == "deref(TryResult)":
            return "deref(try_result)"
        return key
    if keys != sorted(keys, key=canonical_key):
        errors.append(f"line {line_number}: list item names must be in ASCII order")
    return errors


def cheatsheet_lines(source: str) -> list[tuple[int, str]]:
    anchor = source.find(ANCHOR)
    if anchor < 0:
        raise ValueError("missing \\anchor Core_Cheatsheet")

    comment_end = source.find("*/", anchor)
    if comment_end < 0:
        raise ValueError("unterminated Doxygen comment after Core_Cheatsheet")

    before_anchor = source[:anchor]
    first_line = before_anchor.count("\n") + 1
    return [(first_line + offset, line) for offset, line in enumerate(source[anchor:comment_end].splitlines())]


def validate(source: str) -> list[str]:
    try:
        lines = cheatsheet_lines(source)
    except ValueError as error:
        return [str(error)]

    errors: list[str] = []
    contents = []
    for line_number, line in lines:
        match = COMMENT_LINE.match(line)
        if match:
            contents.append((line_number, match.group(1)))

    if not contents or contents[0][1] != "# Cheatsheet":
        errors.append("Core_Cheatsheet must start with standalone `* # Cheatsheet` without a horizontal rule")

    table_lines = [(line_number, text) for line_number, text in contents if "|" in text]
    if len(table_lines) < 3:
        errors.append("aliases table requires separate header, separator, and data-row lines")
    else:
        for line_number, text in table_lines:
            if text.count("|") != 1:
                errors.append(f"line {line_number}: table content must occupy one source line")
        separator_index = next(
            (index for index, (_, text) in enumerate(table_lines) if re.fullmatch(r"[- |]+", text)), None
        )
        if separator_index != 1:
            errors.append("aliases table separator must be the line immediately after its header")

    for line_number, text in contents:
        if len(re.findall(r"(?:^|\s)-\s+\\ref\b", text)) > 1:
            errors.append(f"line {line_number}: each Markdown list item must occupy its own source line")

    item_line = 0
    item_text = ""
    for line_number, text in contents:
        if text.startswith("- "):
            if item_text:
                errors.extend(validate_list_item(item_line, item_text))
            item_line, item_text = line_number, text[2:]
        elif item_text and text.startswith("  "):
            item_text += " " + text.strip()
        elif item_text:
            errors.extend(validate_list_item(item_line, item_text))
            item_text = ""
    if item_text:
        errors.extend(validate_list_item(item_line, item_text))

    return errors


def run_self_test(source: str) -> list[str]:
    errors = validate(source)
    if errors:
        return [f"canonical source failed validation: {error}" for error in errors]

    collapsed = source.replace(" * # Cheatsheet", " * ___ # Cheatsheet", 1)
    if not validate(collapsed):
        return ["negative regression did not reject a collapsed cheatsheet heading"]
    ruled = source.replace(" * # Cheatsheet", " * ___\n * # Cheatsheet", 1)
    if not validate(ruled):
        return ["negative regression did not reject a horizontal rule above the cheatsheet heading"]
    if not validate_list_item(1, "hash_map, has_next"):
        return ["negative regression did not reject nonalphabetical names"]
    if not validate_list_item(1, "hash_map, holds, index"):
        return ["negative regression did not reject mixed initial letters"]
    if validate_list_item(1, r'has_first, has_next, has_rest, has_some, \ref HashMapFactory "hash_map", holds'):
        return ["positive regression rejected alphabetically ordered linked names"]
    if validate_list_item(1, "has_first, has_next, has_rest, has_some, hash_map, hash_set, holds"):
        return ["positive regression rejected ASCII ordering of the Core Functions h group"]
    if not validate_list_item(1, "hash_map, has_first, has_next, has_rest, hash_set, has_some, holds"):
        return ["negative regression did not reject non-ASCII ordering of the Core Functions h group"]
    return []


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", nargs="?", default="src/cljonic-core.hpp")
    parser.add_argument("--self-test", action="store_true", help="verify a deliberately collapsed heading is rejected")
    arguments = parser.parse_args()

    source_path = Path(arguments.source)
    errors = validate(source_path.read_text())
    if arguments.self_test and not errors:
        errors = run_self_test(source_path.read_text())

    if errors:
        print("core-cheatsheet-format:failed")
        print("\n".join(f"  {error}" for error in errors))
        return 1

    print("core-cheatsheet-format:ok")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())