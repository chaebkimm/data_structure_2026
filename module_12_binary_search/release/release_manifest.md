# Module 12 Student Release

From the Module 12 directory, run `python3 release/prepare_student_release.py`. The script creates `dist/module_12_binary_search.zip`. To choose another destination, pass `--output /path/to/module_12_binary_search.zip`. Each run requires a new archive path. An existing destination retains its contents.

## Archive inventory

| Location | Files |
| --- | --- |
| Archive root | `README.md` from `release/student_README.md`, and generated `MANIFEST.txt` |
| `student/` readings | `textbook.md`, `textbook_korean.md`, `ppt_material.md`, `ppt_lab_material.md`, `vocabulary.md` |
| `student/` activities and source | `class_material.md`, `lab.md`, `evidence_template.md`, `rubric.md`, `lab.c`, `lab_driver.c` |
| `diagrams/` | `bst_models.md` |
| `code/` | `README.md`, `Makefile`, `build.ps1` |
| `code/tests/` | `test_lab_core.c`, `test_lab_student.c` |

The manifest starts with the module title and lists all 19 archive paths in sorted order, including its own. The script reads the named source files directly so the packaged C source and slide materials match their repository copies byte for byte.

## Verify an extracted copy

Extract into a fresh directory. From the extracted root run `make -C code core student-tests demo`, or `./code/build.ps1 -Target all` in PowerShell. Both test programs should pass. In the demo, searching for 7 returns array index 3 and BST node index 2. Inserting 8 changes the right child of 7 to node index 6. Repeating the insertion leaves seven nodes in use.
