# Rename project escp → dotmatrix — Implementation Plan

Status: **Done.** Phase 1 merged 2026-11-28 (PR #1); Phase 2 implemented 2026-11-28.

The GitHub repository has been renamed from `escp` to `dotmatrix`
(`https://github.com/urbancamo/dotmatrix`). The local `origin` remote
already points at the new URL. This plan makes the project's own identity
consistent with that name.

## Two meanings of "escp"

`escp` appears in two distinct roles, and only one of them changes:

| Role | Examples | Action |
|------|----------|--------|
| **Project name** (the repo / suite as a whole) | README title, CLAUDE.md heading, Makefile header comment, GitHub link | **Rename** to `dotmatrix` |
| **Epson ESC/P backend** (named after the protocol, like `ibmpp` / `decpp`) | `escp`, `escpmd` binaries and man pages, `md_escp.c`, `requirements/escp/`, `tests/run.sh` `ESCP=` variable, `reference/escp2ref.pdf` | **Keep** |

Renaming the backend binaries would break users' scripts and the
`escp` / `ibmpp` / `decpp` naming pattern, and gain nothing: those tools
really are ESC/P-specific.

## Phase 1 — project identity (recommended scope)

1. **README.md**
   - Retitle to `# dotmatrix — dot-matrix printer control utilities`.
   - Rewrite the opening paragraph to present the suite (ESC/P, IBM
     Proprinter X24E, DEC PPL2), with `escp` described as the Epson tool
     rather than as the project.
   - Add a clone line to *Build and install*:
     `git clone https://github.com/urbancamo/dotmatrix.git`.
2. **CLAUDE.md**
   - Heading `# ESC/P Printer Utility` → `# dotmatrix — Dot Matrix Printer Utilities`.
   - Update the intro paragraph to say it covers Epson ESC/P, IBM
     Proprinter and DEC PPL2 printers (it currently describes only ESC/P).
3. **Makefile** line 1 header comment: “Portable POSIX Makefile for the
   dotmatrix utilities: escp, escpmd, …”.
4. **docs/escpmd-features.md:134** — the link points at a
   nonexistent `https://github.com/anthropics/escp`. Change to
   `[dotmatrix project on GitHub](https://github.com/urbancamo/dotmatrix)`.
   (No test fixture depends on this file; verified with grep.)
5. **Man pages** (`docs/*.1`) — the `.TH` footers read `"escp 1.0.0"`,
   `"escpmd 1.0.0"`, etc. That names the program, which is correct, so
   leave them. Optionally add a `.SH SEE ALSO` /
   project URL line pointing to the repo in each page (`escp.1`,
   `escpmd.1`, `ibmpp.1`, `ibmppmd.1`, `decpp.1`, `decppmd.1`).
6. **Optional:** add a `dist` target / tarball name `dotmatrix-$(VERSION)`
   only if packaging is wanted. There is none today, so it is out of scope
   by default.

Outside the repo (manual, by the user):
- JetBrains `.idea/` is git-ignored and has no `escp` references. If CLion
  shows the project as "escp", rename it via *File ▸ Rename Project*.
- GitHub redirects the old URL, but update any other clones with
  `git remote set-url origin https://github.com/urbancamo/dotmatrix.git`.

## Phase 2 — shared-core naming (optional, larger refactor)

The shared core still carries the Epson prefix even though the IBM and
DEC backends use it as well:

| Current | Used by | Possible new name |
|---------|---------|-------------------|
| `src/escp_codes.{c,h}`: `escp_emit*`, `escp_set_progname`, `escp_text*`, write-error handling | escp, ibmpp (50 calls), decpp (21 calls) | split out generic I/O into `src/dm_io.{c,h}` with a `dm_` prefix; keep ESC/P-specific commands in `escp_codes` |
| `src/escpmd.c`: the Markdown driver shared by escpmd, ibmppmd, decppmd | all three `*md` binaries | `src/md_main.c` (or `dmmd.c`) |
| Makefile `ESCPMD_OBJ` | all `*md` link lines | `MDMAIN_OBJ` |

This is a mechanical rename with no change in behaviour. The byte-exact
test suite (`make test`) is the safety net. It is independent of the
GitHub rename, so it could be a separate branch or PR.

## Verification

- `make clean && make` builds all six binaries with no new warnings.
- `make test` passes, with byte-identical output in all six suites.
- `git grep -n -i 'escp'` afterwards shows only the backend references
  from the "Keep" row above (plus Phase 2 names if it is deferred).
- `man ./docs/escp.1` and the other pages still render.

## Decisions

- **Scope:** Phase 1 first (PR #1), then Phase 2 as a separate change. The optional man-page URL and `dist` target were not done.
- **Phase 2 as built:** the generic layer is `src/dm_io.{c,h}` with a `dm_`
  prefix: `dm_set_progname`, `dm_die`, `dm_emit`/`1`/`2`/`3`,
  `dm_emit_esc_word` (was `escp_emit_word`), `dm_text`, `dm_textn` and
  `dm_textn_crlf`. `escp_emit_escp2_word` stays in `escp_codes`
  (ESC/P 2 only). `ibmpp`, `ibmppmd`, `decpp` and `decppmd` no longer link
  `escp_codes.o`. The default program name in error messages is now
  `dotmatrix`, but every binary sets its own. `src/escpmd.c` became
  `src/md_main.c` (Makefile `MDMAIN_OBJ`). Historical plans under
  `requirements/` still use the old names on purpose.
