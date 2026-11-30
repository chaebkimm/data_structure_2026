"""Package the Module 12 binary search and BST lab for students."""
import argparse
from pathlib import Path
from zipfile import ZIP_DEFLATED, ZipFile


PACKAGE_FILES = (
    "student/textbook.md",
    "student/textbook_korean.md",
    "student/ppt_material.md",
    "student/ppt_lab_material.md",
    "student/class_material.md",
    "student/vocabulary.md",
    "student/lab.md",
    "student/evidence_template.md",
    "student/rubric.md",
    "student/lab.c",
    "student/lab_driver.c",
    "diagrams/bst_models.md",
    "code/README.md",
    "code/Makefile",
    "code/build.ps1",
    "code/tests/test_lab_core.c",
    "code/tests/test_lab_student.c",
)


def main():
    module = Path(__file__).resolve().parent.parent
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path,
                        default=module / "dist/module_12_binary_search.zip")
    args = parser.parse_args()

    files = {name: (module / name).read_bytes() for name in PACKAGE_FILES}
    files["README.md"] = (module / "release/student_README.md").read_bytes()
    inventory = sorted([*files, "MANIFEST.txt"])
    files["MANIFEST.txt"] = (
        "Module 12 — Binary Search and Binary Search Trees\n"
        + "\n".join(inventory) + "\n"
    ).encode("utf-8")

    args.output.parent.mkdir(parents=True, exist_ok=True)
    with ZipFile(args.output, "x", ZIP_DEFLATED) as archive:
        for name in inventory:
            archive.writestr(name, files[name])
    print(args.output.resolve())


if __name__ == "__main__":
    main()
