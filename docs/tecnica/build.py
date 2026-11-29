import re, html, glob, os, math, subprocess
R = os.path.dirname(os.path.abspath(__file__))
cfg = {"titulo": "Documentación técnica", "subtitulo": "Taller de Programación",
       "autores": ["Barletta · Docampo", "Garcia Palau · Vezzulla"], "arte": "../arte", "iconos_default": "extras.png"}

diag_dir = os.path.join(R, 'diagramas')
img_dir = os.path.join(diag_dir, 'img')
pumls = sorted(glob.glob(os.path.join(diag_dir, '*.puml')))
pendientes = [
    p for p in pumls
    if not os.path.exists(os.path.join(img_dir, os.path.splitext(os.path.basename(p))[0] + '.svg'))
    or os.path.getmtime(p) > os.path.getmtime(os.path.join(img_dir, os.path.splitext(os.path.basename(p))[0] + '.svg'))
]
if pendientes:
    os.makedirs(img_dir, exist_ok=True)
    subprocess.run(['plantuml', '-tsvg', '-o', img_dir, *pendientes], check=True)
    print('PlantUML SVG generados:', len(pendientes))

caps = []
for f in sorted(glob.glob(os.path.join(R, 'capitulos', '*.html'))):
    t = open(f, encoding='utf8').read()
    m = re.match(r'\s*<!--\s*cap:\s*(.*?)\s*(?:\|\s*icono:\s*(.*?))?\s*-->', t)
    if m:
        nombre = m.group(1)
    else:
        base = os.path.splitext(os.path.basename(f))[0]
        nombre = re.sub(r'^\d+[-_]?\s*', '', base)
        nombre = nombre.replace('-', ' ')
        nombre = nombre.title()
    icono = (m.group(2) if m and m.group(2) else cfg["iconos_default"])
    paginas = []
    for sm in re.finditer(r'<section class="page[^"]*"\s+id="([^"]+)"[^>]*>\s*<h2>(.*?)</h2>', t, re.S):
        if 'data-toc="no"' not in sm.group(0): paginas.append((sm.group(1), re.sub('<.*?>', '', sm.group(2))))
    def puml(mm):
        n = mm.group(1); cap = mm.group(2)
        return ('<figure class="shot" data-puml="%s"><img src="diagramas/img/%s.svg" alt="" '
                'onerror="this.parentNode.classList.add(\'falta\')">'
                '<span class="hueco">FALTA diagramas/%s.puml</span>%s</figure>') % (n, n, n, cap)
    t = re.sub(r'<figure\s+class="shot"\s+data-puml="([^"]+)"\s*>(.*?)</figure>', lambda mm: puml(mm), t, flags=re.S)
    caps.append((nombre, icono, paginas, t))

hojas = max(2, math.ceil(len(caps) / 4)); hojas += hojas % 2
por = math.ceil(len(caps) / hojas) if caps else 1
indice = ''
for h in range(hojas):
    bloque = ''
    for nombre, icono, pags, _ in caps[h * por:(h + 1) * por]:
        links = ''.join('<a href="#%s"><b>%s</b><i></i><b>0</b></a>' % (i, t) for i, t in pags)
        bloque += '<div class="capitulo"><h4><img alt="" src="%s/%s">%s</h4>%s</div>' % (cfg["arte"], icono, html.escape(nombre), links)
    indice += '<section class="page indice-pg" id="indice-%d"><h2>Índice</h2><div class="indice-n">%s</div></section>\n' % (h + 1, bloque)

autores = '<br>'.join(cfg["autores"])
titulo_portada = '<br>'.join(html.escape(w) for w in cfg["titulo"].split())
portada = ('<div id="portada"><button id="tapa" aria-label="Abrir"><span id="etiqueta"><span class="tit">%s</span></span>'
           '<span id="cara"><span class="g"><b>%s</b>%s</span></span></button>'
           '<span id="abrir">Click en el libro para abrirlo</span></div>') % (titulo_portada, html.escape(cfg["subtitulo"]), autores)

salida = f'''<!DOCTYPE html>
<html lang="es"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>{html.escape(cfg["titulo"])} · Stardew Valley</title>
<link rel="stylesheet" href="css/libro.css">
</head><body>
{portada}
<main class="libro">
{indice}{''.join(c[3] + chr(10) for c in caps)}<button class="esq" id="eant" aria-label="Página anterior"></button><button class="esq" id="esig" aria-label="Página siguiente"></button></main>
<nav><button id="ant">◀ Anterior</button><button id="ind" aria-label="Índice">Índice</button><span id="num"></span><button id="sig">Siguiente ▶</button></nav>
<div id="zoom"><img alt=""></div>
<script src="js/libro.js"></script>
</body></html>'''
open(os.path.join(R, 'index.html'), 'w', encoding='utf8').write(salida)
print('index.html generado:', len(caps), 'capítulos,', sum(len(c[2]) for c in caps), 'páginas de contenido,', hojas, 'hojas de índice')
