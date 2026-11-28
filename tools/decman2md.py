#!/usr/bin/env python3
"""Convert a 1990s DEC printer manual PDF into hyperlinked Markdown:
one file per chapter/appendix, a linked contents page, figures rendered
as PNG, and Section/Chapter/Appendix/Table/Figure references (plus, for
command references, command mnemonics) turned into links.

Usage: decman2md.py --profile la75|ppl2 INPUT.pdf OUTDIR

Profiles:
  la75  LA75 Plus Companion Printer Installation and User Guide (LA75EUG1.pdf)
  ppl2  DEC PPL2 Programming Reference Manual (PPLV2PMB.PDF)
"""
import argparse, os, re, sys, collections
import fitz

PROFILES = {
    'la75': {
        'title': 'LA75 Plus Companion Printer: Installation and User Guide',
        'about': 'Digital Equipment Corporation, first printing July 1991.',
        'heading_font': 'AvantGarde-Demi',
        'first_body': 10,         # Preface; earlier pages are the printed Contents
        'header_y': 0,            # no running headers
        'steps': True,            # bold numbered installation steps
        'code_blocks': False,
        'commands': False,
        'stop_at': None,
        'page_example': 'd-3',
    },
    'ppl2': {
        'title': 'Digital ANSI-Compliant Printing Protocol Level 2 Programming Reference Manual',
        'about': 'Digital Equipment Corporation, order number EK-PPLV2-PM (DEC PPL2).',
        'heading_font': 'Helvetica-Bold',
        'first_body': 11,
        'header_y': 190,          # running header (entry name) at y=176
        'steps': False,
        'code_blocks': True,      # Format sections: Courier laid out in columns
        'commands': True,         # Command Dictionary entries: "DECSHORP — ..."
        'stop_at': 'Index',
        'page_example': '7-45',
    },
}

ap = argparse.ArgumentParser()
ap.add_argument('--profile', choices=PROFILES, required=True)
ap.add_argument('src'); ap.add_argument('out')
args = ap.parse_args()
P = PROFILES[args.profile]
SRC, OUT = args.src, args.out
PDF_NAME = os.path.basename(SRC)
IMG = os.path.join(OUT, 'images')
os.makedirs(IMG, exist_ok=True)
doc = fitz.open(SRC)

LIG = {'ﬁ': 'fi', 'ﬂ': 'fl', 'ﬀ': 'ff', 'ﬃ': 'ffi', 'ﬄ': 'ffl',
       '’': "'", '‘': "'", '“': '"', '”': '"'}
def clean(t):
    for a, b in LIG.items(): t = t.replace(a, b)
    return t

def slug(t):
    return re.sub(r'[^a-z0-9]+', '-', t.lower().replace('–', '-')).strip('-')

# ---------------------------------------------------------------- page model

class Seg:
    """A run of text on one row: x position plus styled spans."""
    def __init__(self, line):
        self.x0, self.y0, self.x1, self.y1 = line['bbox']
        self.spans = [s for s in line['spans'] if s['text'].strip() or s['text'] == ' ']
        s = line['spans'][0]
        self.font, self.size = s['font'], round(s['size'])
        main = max(sp['size'] for sp in line['spans'])
        # superscript footnote markers: small digits inside a larger line
        base = max(line['spans'], key=lambda sp: sp['size'])['bbox'][1]
        self.sup = lambda sp: (sp['size'] < 0.85 * main and sp['text'].strip().isdigit()
                               and sp is not line['spans'][0] and sp['bbox'][1] < base - 0.5)
        self.raw = clean(''.join(sp['text'] for sp in line['spans'] if not self.sup(sp))).strip()

    def md(self):
        """Markdown with bold/italic/code for this segment's spans."""
        out, cur, buf = [], None, ''
        def style(s):
            f = s['font']
            if f.startswith('Courier'): return 'code'
            if 'Bold' in f or f.startswith('AvantGarde-Demi'): return 'b'
            if 'Italic' in f: return 'i'
            return None
        def flush():
            nonlocal buf
            if not buf: return
            core = buf.strip()
            lead = buf[:len(buf) - len(buf.lstrip())]
            trail = buf[len(buf.rstrip()):]
            if core and cur == 'code': core = '`' + core.replace('`', "'") + '`'
            elif core and cur == 'b': core = '**' + core + '**'
            elif core and cur == 'i': core = '*' + core + '*'
            out.append(lead + core + trail)
            buf = ''
        for s in self.spans:
            if self.sup(s):
                flush(); out.append(f'<sup>{s["text"].strip()}</sup>'); continue
            st = style(s)
            if st != cur and s['text'].strip():
                flush(); cur = st
            buf += clean(s['text'])
        flush()
        return re.sub(r'\s+', ' ', ''.join(out)).strip()

def rows_of(page):
    segs = []
    for b in page.get_text('dict')['blocks']:
        for l in b.get('lines', []):
            s = Seg(l)
            if s.raw: segs.append(s)
    segs.sort(key=lambda s: (round(s.y0), s.x0))
    rows = []
    for s in segs:
        if rows and abs(rows[-1][0].y0 - s.y0) < 3.5:
            rows[-1].append(s)
        else:
            rows.append([s])
    for r in rows: r.sort(key=lambda s: s.x0)
    return rows

def figures_of(page):
    """Cluster non-rule drawings into figure regions; return (figures, bullets)."""
    rects = []
    for g in page.get_drawings():
        r = g['rect']
        if r.height < 1.5 and r.width > 40: continue      # table rule
        rects.append(fitz.Rect(r))
    clusters = []
    for r in rects:
        r2 = fitz.Rect(r.x0 - 12, r.y0 - 12, r.x1 + 12, r.y1 + 12)
        hit = [c for c in clusters if c.intersects(r2)]
        for c in hit: clusters.remove(c); r |= c
        clusters.append(fitz.Rect(r))
    changed = True
    while changed:                       # merge clusters that now overlap
        changed = False
        for a in clusters:
            for b in clusters:
                if a is not b and fitz.Rect(a.x0-12, a.y0-12, a.x1+12, a.y1+12).intersects(b):
                    clusters.remove(b); clusters.remove(a); clusters.append(a | b)
                    changed = True; break
            if changed: break
    figs = [c for c in clusters if c.width > 60 and c.height > 40]
    bullets = [c for c in clusters if c.width < 12 and c.height < 12]
    return figs, bullets

# ---------------------------------------------------------------- pass 1: events

PAGE_H = doc[0].rect.height
FIRST_BODY = P['first_body']
events = []                # (page_no, kind, data)

def label_of(rows):
    for r in rows:
        if r[0].y0 > PAGE_H - 80:
            for s in r:
                m = re.search(r'(?:^|\s)([0-9A-D]+–[0-9]+|[ivx]+)$', s.raw)
                if m: return m.group(1)
    return None

fig_count = collections.Counter()
for pno in range(FIRST_BODY - 1, len(doc)):
    page = doc[pno]
    rows = rows_of(page)
    if P['stop_at'] and any(r[0].size == 20 and ' '.join(s.raw for s in r) == P['stop_at'] for r in rows):
        break
    label = label_of(rows)
    events.append((pno + 1, 'page', label))
    figs, bullets = figures_of(page)
    rows = [r for r in rows if r[0].y0 < PAGE_H - 80          # drop footer
            and not (r[0].y0 < P['header_y'] and r[0].size == 11)]   # running header
    def is_label_row(r):
        return all(len(s.raw) <= 3 for s in r)
    grown = True
    while grown:
        grown = False
        for k, f in enumerate(figs):
            for r in rows:
                rr = fitz.Rect(min(s.x0 for s in r), r[0].y0, max(s.x1 for s in r), max(s.y1 for s in r))
                if rr in f or not is_label_row(r): continue
                near = fitz.Rect(f.x0 - 30, f.y0 - 30, f.x1 + 30, f.y1 + 30)
                if near.intersects(rr):
                    figs[k] = f = f | rr; grown = True
    items = []
    for f in figs:
        items.append((f.y0, 'figure', f))
    for r in rows:
        cy = (r[0].y0 + r[0].y1) / 2
        inside = [f for f in figs if f.y0 - 4 <= cy <= f.y1 + 4 and r[0].x0 >= f.x0 - 30]
        if inside:
            continue                    # label inside a figure: it is in the image
        bul = any(abs((b.y0 + b.y1) / 2 - cy) < 6 and b.x1 <= r[0].x0 + 2 for b in bullets)
        items.append((r[0].y0, 'row', (r, bul)))
    items.sort(key=lambda i: i[0])
    for _, kind, data in items:
        if kind == 'figure':
            fig_count[pno] += 1
            name = f'page-{pno + 1:03d}-{fig_count[pno]}.png'
            clip = fitz.Rect(data.x0 - 8, data.y0 - 8, data.x1 + 8, data.y1 + 8) & page.rect
            # include label text that pokes out of the drawing region
            for r in rows:
                for s in r:
                    sr = fitz.Rect(s.x0, s.y0, s.x1, s.y1)
                    if sr.intersects(clip) and not sr in clip and s.size < 9:
                        clip |= sr
            page.get_pixmap(clip=clip, dpi=150, colorspace=fitz.csGRAY).save(os.path.join(IMG, name))
            events.append((pno + 1, 'figure', name))
        else:
            events.append((pno + 1, 'row', data))

# ---------------------------------------------------------------- pass 2: structure

CHAPTERS = []   # [title, slug, filename, blocks]
anchors = {}    # anchor id -> filename
commands = {}   # mnemonic -> anchor id of its first Command Dictionary entry

def new_file(num, title):
    if num is None:
        fn = slug(title) + '.md'
    elif num.isdigit():
        fn = f'chapter-{num}-{slug(title)}.md'
    else:
        fn = f'appendix-{num.lower()}-{slug(title)}.md'
    CHAPTERS.append({'num': num, 'title': title, 'file': fn, 'out': []})
    if num: anchors[('chapter' if num.isdigit() else 'appendix') + '-' + num.lower()] = fn

def emit(line=''):
    CHAPTERS[-1]['out'].append(line)

def anchor(aid):
    anchors[aid] = CHAPTERS[-1]['file'] if CHAPTERS else None
    emit(f'<a id="{aid}"></a>')

def is_demi(s, size): return s.font.startswith(P['heading_font']) and s.size == size

para, para_x, last_y = [], None, None
list_mode = None          # None | 'ol' | 'ul'
table = None              # dict(caption, rows)
pending_chapter_num = None
caption = None            # (kind, id, title) awaiting a figure or table
page_label = None

def flush_para():
    global para, para_x
    if para:
        text = ' '.join(para)
        text = re.sub(r'(\w)- (\w)', r'\1-\2', text)     # line-end hyphen
        prefix = {'ol': '', 'ul': '- '}.get(list_mode, '')
        if list_mode == 'ol' and not re.match(r'\d+\. |[A-Z]\. ', text):
            prefix = '   '                                  # continuation in step
        if list_mode == 'ul' and para_x is not None and para_x == 'cont':
            prefix = '  '
        emit(prefix + text)
        emit()
    para, para_x = [], None

def flush_table():
    global table
    if not table: return
    rows = table['rows']
    if rows:
        xs = sorted(s.x0 for r in rows for s in r)
        cols = []
        for x in xs:
            if not cols or x - cols[-1][-1] > 10: cols.append([x])
            else: cols[-1].append(x)
        starts = [min(c) for c in cols if len(c) >= max(1, len(rows) // 8)] or [xs[0]]
        def col_of(x):
            i = 0
            for k, st in enumerate(starts):
                if x >= st - 6: i = k
            return i
        # right edge of each column, to tell a wrapped line from a hard break
        right = [0] * len(starts)
        for r in rows:
            for s in r: right[col_of(s.x0)] = max(right[col_of(s.x0)], s.x1)
        logical, header, last_x1 = [], None, []
        for r in rows:
            cells = [''] * len(starts); x1s = [0] * len(starts)
            for s in r:
                c = col_of(s.x0)
                cells[c] = (cells[c] + ' ' + s.md()).strip(); x1s[c] = s.x1
            is_head = all(is_demi(s, 9) for s in r)
            if is_head and not logical:
                if header is None: header = cells
                else: header = [(a + ' ' + b).strip() for a, b in zip(header, cells)]
                continue
            for k in range(len(cells) - 1):        # "**10** 11 2/3 inches" -> two cells
                m = re.match(r'(\*\*\d+\*\*) (.+)', cells[k])
                if m and not cells[k + 1]: cells[k], cells[k + 1] = m.group(1), m.group(2)
            value_row = any(re.fullmatch(r'\*\*\d+\*\*', c) for c in cells[1:])
            if cells[0] or value_row or not logical:
                logical.append(cells); last_x1.append(x1s)
            else:
                for k, v in enumerate(cells):
                    if not v: continue
                    prev = logical[-1][k]
                    wrapped = last_x1[-1][k] > right[k] - 50
                    newitem = re.match(r'`?(Pn\b|Ps\b|P\d)|Code-page|EM ', v)
                    sep = ' ' if not prev or (wrapped and not newitem) else '<br>'
                    logical[-1][k] = (prev + sep + v).strip()
                    last_x1[-1][k] = x1s[k]
        if header: header = [c.replace('**', '') for c in header]
        if header is None: header = [''] * len(starts)
        header = [h or ('Meaning' if k and header[k-1] == 'Value' else '') for k, h in enumerate(header)]
        esc = lambda c: c.replace('|', '\\|')
        emit('| ' + ' | '.join(esc(c) for c in header) + ' |')
        emit('|' + '|'.join('---' for _ in header) + '|')
        for cells in logical:
            emit('| ' + ' | '.join(esc(c) for c in cells) + ' |')
        emit()
    table = None

code = []                 # pending preformatted lines

def mono(row):
    """Lay a row of Courier segments out in columns, as printed."""
    line = ''
    for s in row:
        col = max(0, round((s.x0 - 96) / (0.6 * max(s.size, 9))))
        if line and col <= len(line): col = len(line) + 1
        line = line.ljust(col) + s.raw
    return line.rstrip()

def flush_code():
    global code
    if code:
        emit('```'); [emit(l) for l in code]; emit('```'); emit()
    code = []

def end_blocks():
    global list_mode
    flush_para(); flush_code(); flush_table(); list_mode = None

i = 0
while i < len(events):
    pno, kind, data = events[i]; i += 1
    if kind == 'page':
        page_label = data
        flush_para()
        if data and CHAPTERS:
            emit(f'<a id="page-{slug(data)}"></a>'); emit()
        last_y = None
        continue
    if kind == 'figure':
        end_blocks()
        alt = caption[2] if caption and caption[0] == 'Figure' else f'Figure on page {page_label}'
        emit(f'![{alt}](images/{data})'); emit()
        caption = None
        continue

    row, bullet = data
    if ' '.join(s.raw for s in row).strip() == '(continued on next page)': continue
    first = row[0]
    text_all = ' '.join(s.raw for s in row)

    # chapter openers: 36pt number then 20pt title
    if is_demi(first, 36):
        pending_chapter_num = first.raw; continue
    if is_demi(first, 20):
        end_blocks()
        new_file(pending_chapter_num, text_all)
        pending_chapter_num = None
        title = (f'{CHAPTERS[-1]["num"]} ' if CHAPTERS[-1]['num'] and CHAPTERS[-1]['num'].isdigit()
                 else f'Appendix {CHAPTERS[-1]["num"]}: ' if CHAPTERS[-1]['num'] else '') + text_all
        emit(f'# {title}'); emit()
        if page_label: emit(f'<a id="page-{slug(page_label)}"></a>'); emit()
        last_y = first.y0
        continue
    if not CHAPTERS: continue

    # captions
    m = re.match(r'(Table|Figure) ([0-9A-D]–\d+|\d+)( \(Cont\.\))?', text_all)
    if is_demi(first, 10) and m:
        end_blocks()
        title = text_all[m.end():].strip()
        # caption titles can wrap onto the next row at the same x
        while i < len(events) and events[i][1] == 'row':
            nr = events[i][2][0]
            if is_demi(nr[0], 10) and abs(nr[0].x0 - row[-1].x0) < 4 and nr[0].y0 - row[0].y0 < 14:
                title += ' ' + ' '.join(s.raw for s in nr); i += 1
            else: break
        title = re.sub(r'(\w)1$', r'\1', title)               # footnote mark
        cid = f'{m.group(1).lower()}-{slug(m.group(2))}'
        cont = bool(m.group(3))
        if not cont: anchor(cid)
        label = f'{m.group(1)} {m.group(2)}{m.group(3) or ""}'
        emit(f'**{label}: {title}** ([PDF page {page_label}](../{PDF_NAME}#page={pno}))'); emit()
        caption = (m.group(1), cid, f'{label}: {title}')
        if m.group(1) == 'Table':
            table = {'rows': []}
        last_y = row[0].y0
        continue

    # section headings: 14pt (##), 12pt (###), 10pt numbered (####)
    num = re.match(r'(\d+(\.\d+)+|[A-D](\.\d+)+)$', first.raw)
    if is_demi(first, 14) or is_demi(first, 12) or (is_demi(first, 10) and num):
        end_blocks()
        level = {14: '##', 12: '###', 10: '####'}[first.size]
        inline = re.match(r'((?:\d+|[A-D])(?:\.\d+)+) ', text_all)
        if num:
            anchor('s-' + slug(first.raw))
            heading = first.raw + ' ' + ' '.join(s.raw for s in row[1:])
        elif inline:
            anchor('s-' + slug(inline.group(1)))
            heading = text_all
        else:
            heading = text_all
        cm = P['commands'] and level == '##' and re.match(r'([A-Z][A-Z0-9*/]+)\b[^—]*—', heading)
        if cm:
            aid = 'cmd-' + slug(cm.group(1))
            n = 2
            while aid in anchors: aid = f'cmd-{slug(cm.group(1))}-{n}'; n += 1
            anchor(aid)
            commands.setdefault(cm.group(1), aid)
        emit(f'{level} {heading}'); emit()
        last_y = first.y0
        continue

    # table rows
    if table is not None:
        gap = first.y0 - last_y if last_y is not None else 0
        if text_all.startswith('(continued on next page)'):
            continue
        if first.size <= 8 and re.match(r'\d', first.raw):
            flush_table()
        tx0 = min((s.x0 for r in table['rows'] for s in r), default=first.x0) if table else 0
        prose = (len(row) == 1 and first.x1 - first.x0 > 300 and first.x0 < tx0 + 20
                 and not first.font.startswith(P['heading_font']))
        if table is None: pass
        elif (gap > 40 or prose) and table['rows']:
            flush_table()
        else:
            table['rows'].append(row); last_y = first.y0
            continue
    # an unlabelled table: a header row of 9pt bold cells
    if len(row) > 1 and all(is_demi(s, 9) for s in row):
        end_blocks()
        table = {'rows': [row]}; last_y = first.y0
        continue

    # numbered / lettered steps
    if P['steps'] and is_demi(first, 10) and re.fullmatch(r'\d+|[A-Z]', first.raw) and len(row) > 1:
        flush_para(); flush_table()
        list_mode = 'ol'
        marker = first.raw + '.'
        para = [marker + ' ' + ' '.join(s.md() for s in row[1:])]
        para_x = row[1].x0; last_y = first.y0
        continue

    # Format blocks: rows made of whole Courier segments
    if P['code_blocks'] and all(sp['font'].startswith('Courier') for sp in first.spans) \
            and (len(row) > 1 or first.x0 > 100):
        flush_para(); code.append(mono(row)); last_y = first.y0
        continue
    flush_code()
    # "•" printed as text
    if first.raw == '•' and len(row) > 1:
        bullet, row = True, row[1:]
        first = row[0]

    # body text
    x = first.x0
    gap = first.y0 - last_y if last_y is not None else 99
    line = ' '.join(s.md() for s in row)
    if first.size <= 8:
        line = re.sub(r'^(\d)(?=[A-Z])', r'<sup>\1</sup> ', line)
    if bullet:
        flush_para(); list_mode = 'ul'
        para, para_x = [line], x
    elif para and gap < 15 and (para_x is None or isinstance(para_x, str) or abs(x - para_x) < 4):
        para.append(line)
    else:
        flush_para()
        if list_mode and x < 100 and not bullet:
            list_mode = None
        para, para_x = [line], x
        if list_mode == 'ul':
            para_x = 'cont'
    last_y = first.y0
end_blocks()

# ---------------------------------------------------------------- cross-references

def file_of(aid):
    return anchors.get(aid)

def link_refs(text, here):
    if text.startswith('#') or text.startswith('<a id'):
        return text
    def repl(m):
        whole = m.group(0)
        kind, ref = m.group(1), m.group(2)
        if kind == 'Section':  aid = 's-' + slug(ref)
        elif kind == 'Chapter': aid = 'chapter-' + ref
        elif kind == 'Appendix': aid = 'appendix-' + ref.lower()
        else: aid = kind.lower() + '-' + slug(ref)
        fn = file_of(aid)
        if not fn: return whole
        target = ('' if fn == here else fn) + ('' if aid.startswith(('chapter', 'appendix')) else '#' + aid)
        return f'[{whole}]({target or "#"})'
    # don't touch inline code or existing links
    parts = re.split(r'(`[^`]*`|\[[^\]]*\]\([^)]*\))', text)
    pat = r'\b(Section|Chapter|Appendix|Table|Figure)\s+(\d+(?:\.\d+)+|\d+|[A-D](?:\.\d+)*|[0-9A-D]–\d+)\b'
    for k in range(0, len(parts), 2):
        parts[k] = re.sub(pat, repl, parts[k])
    if commands:
        seen = {current_cmd}
        def crepl(m):
            mn = m.group(1)
            if mn in seen or mn not in commands: return mn
            seen.add(mn)
            fn = anchors[commands[mn]]
            return f'[{mn}]({"" if fn == here else fn}#{commands[mn]})'
        parts = re.split(r'(`[^`]*`|\[[^\]]*\]\([^)]*\))', ''.join(parts))
        for k in range(0, len(parts), 2):
            parts[k] = re.sub(r'(?<![\w-])(' + CMD_RE + r')(?![\w-])', crepl, parts[k])
    return ''.join(parts)

# ---------------------------------------------------------------- write files

def nav(idx):
    prev = CHAPTERS[idx - 1] if idx > 0 else None
    nxt = CHAPTERS[idx + 1] if idx + 1 < len(CHAPTERS) else None
    bits = []
    if prev: bits.append(f'[← {heading_of(prev)}]({prev["file"]})')
    bits.append('[Contents](README.md)')
    if nxt: bits.append(f'[{heading_of(nxt)} →]({nxt["file"]})')
    return ' · '.join(bits)

def heading_of(ch):
    n = ch['num']
    if not n: return ch['title']
    return (f'{n} ' if n.isdigit() else f'Appendix {n}: ') + ch['title']

CMD_RE = '|'.join(sorted(map(re.escape, commands), key=len, reverse=True)) or '(?!)'
current_cmd = None
toc = []
for idx, ch in enumerate(CHAPTERS):
    lines, out = ch['out'], []
    in_code = False
    # drop duplicated consecutive paragraphs
    for l in lines:
        if l and out and len(out) >= 2 and out[-2] == l and not in_code: continue
        if l == '```': in_code = not in_code
        hm = re.match(r'## ([A-Z][A-Z0-9*/]+)\b[^—]*—', l)
        if hm: current_cmd = hm.group(1)
        elif l.startswith('# '): current_cmd = None
        out.append(l if in_code or l == '```' else link_refs(l, ch['file']))
    body = '\n'.join(out)
    body = re.sub(r'\n{3,}', '\n\n', body).strip() + '\n'
    body = re.sub(r'\*\* \*\*', ' ', body)
    body = re.sub(r'(?<=[^*\s])\* \*(?=[^*\s])', ' ', body)
    with open(os.path.join(OUT, ch['file']), 'w') as f:
        f.write(nav(idx) + '\n\n' + body + '\n---\n\n' + nav(idx) + '\n')
    toc.append(f'- [{heading_of(ch)}]({ch["file"]})')
    prev = ''
    for l in lines:
        m = re.match(r'(##|###) (.*)', l)
        if m and not (P['commands'] and m.group(1) == '###' and not re.match(r'[\dA-D]', m.group(2))):
            depth = '  ' if m.group(1) == '##' else '    '
            am = re.match(r'<a id="((?:s|cmd)-[^"]+)"></a>$', prev)
            frag = am.group(1) if am else re.sub(r'[^a-z0-9 -]', '', m.group(2).lower()).replace(' ', '-')
            toc.append(f'{depth}- [{m.group(2)}]({ch["file"]}#{frag})')
        if l: prev = l

with open(os.path.join(OUT, 'README.md'), 'w') as f:
    ex = P['page_example']
    f.write(f"""# {P['title']}

{P['about']}
Converted to Markdown from [{PDF_NAME}](../{PDF_NAME}) by
[`tools/decman2md.py`](../../../tools/decman2md.py) (profile `{args.profile}`);
check the PDF when exact layout matters. Figures and the character-set
code tables are images cropped from the PDF.

Links of the form `#page-{ex}` jump to the start of printed page
{ex.upper()}, so page references from other documents still work.

## Contents

""" + '\n'.join(toc) + '\n')
print('chapters:', [c['file'] for c in CHAPTERS])
print('anchors:', len(anchors), 'figures:', sum(fig_count.values()))
