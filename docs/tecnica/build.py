import re, html, glob, os, math, subprocess, base64
from urllib.parse import quote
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

fuente = os.path.join(R, 'assets', 'ui', 'fuente-sv.ttf')
if os.path.exists(fuente):
    with open(fuente, 'rb') as archivo_fuente:
        fuente_b64 = base64.b64encode(archivo_fuente.read()).decode('ascii')
    estilo_fuente = (
        '<style>@font-face{font-family:\'SV\';src:url(data:font/ttf;base64,%s)}'
        'text{font-family:\'SV\',monospace!important}</style>' % fuente_b64)
    for svg in glob.glob(os.path.join(img_dir, '*.svg')):
        with open(svg, encoding='utf8') as archivo_svg:
            contenido = archivo_svg.read()
        if 'font-family:\'SV\'' in contenido:
            continue
        with open(svg, 'w', encoding='utf8') as archivo_svg:
            archivo_svg.write(contenido.replace('</svg>', estilo_fuente + '</svg>', 1))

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
    for k, (nombre, icono, pags, _) in enumerate(caps[h * por:(h + 1) * por], h * por + 1):
        links = ''.join('<a href="#%s"><b>%s</b><i></i><b>0</b></a>' % (i, t) for i, t in pags)
        bloque += '<div class="capitulo"><h4><a href="#apertura-%d"><img alt="" src="%s/%s">%s</a></h4>%s</div>' % (k, cfg["arte"], icono, html.escape(nombre), links)
    indice += '<section class="page indice-pg" id="indice-%d"><h2>Índice</h2><div class="indice-n">%s</div></section>\n' % (h + 1, bloque)

colores = {'r': '#b3300f', 'n': '#f6b35c', 'd': '#dc7b05', 'm': '#853605', 'c': '#fff0cc', 'v': '#6f8f2f', 'l': '#9bb84a'}
sprites = {
    'flor': ['...rrr...',
             '...rnr...',
             '...rrr...',
             'rrr.d.rrr',
             'rnrdcdrnr',
             'rrr.d.rrr',
             '...rrr...',
             '...rnr...',
             '...rrr...'],
    'brote': ['.vv.....vv.',
              'vllv...vllv',
              'vlllv.vlllv',
              '.vlllvlllv.',
              '..vvlvlvv..',
              '....vvv....',
              '.....v.....',
              '.....v.....',
              '...mmmmm...',
              '.mmdddddmm.'],
    'estrella': ['...d...',
                 '...d...',
                 '..dnd..',
                 'ddncndd',
                 '..dnd..',
                 '...d...',
                 '...d...'],
    'punto': ['.d.',
              'dnd',
              '.d.'],
}

def pixeles(nombre, x=0, y=0):
    return ''.join('<rect x="%d" y="%d" width="1" height="1" fill="%s"/>' % (x + i, y + j, colores[c])
                   for j, fila in enumerate(sprites[nombre]) for i, c in enumerate(fila) if c != '.')

def url_svg(ancho, alto, cuerpo):
    svg = ('<svg xmlns="http://www.w3.org/2000/svg" width="%d" height="%d" viewBox="0 0 %d %d" '
           'shape-rendering="crispEdges">%s</svg>') % (ancho * 8, alto * 8, ancho, alto, cuerpo)
    return 'url("data:image/svg+xml,%s")' % quote(svg)

mosaico = (pixeles('flor', 5, 5) + pixeles('brote', 28, 27) + pixeles('estrella', 30, 6) + pixeles('estrella', 6, 29)
           + ''.join(pixeles('punto', x, y) for x, y in ((19, 0), (19, 19), (0, 19), (42, 19), (19, 42))))
variables = ['--ap-estampado:' + url_svg(45, 45, mosaico)]
variables += ['--ap-%s:%s' % (n, url_svg(len(sprites[n][0]), len(sprites[n]), pixeles(n))) for n in ('flor', 'brote', 'estrella')]
estilo_apertura = '<style>:root{%s}</style>' % ';'.join(variables)

def romano(n):
    r = ''
    for valor, letra in ((100, 'C'), (90, 'XC'), (50, 'L'), (40, 'XL'), (10, 'X'), (9, 'IX'), (5, 'V'), (4, 'IV'), (1, 'I')):
        while n >= valor:
            r += letra; n -= valor
    return r

def apertura(numero, nombre, icono):
    lamina = ('<section class="page apertura lamina" data-toc="no"><div class="ap-estampado">'
              '<div class="ap-medallon"><img alt="" src="%s/%s"></div></div></section>\n') % (cfg["arte"], icono)
    divisor = '<div class="ap-divisor"><i></i><span class="ap-%s"></span><i></i></div>'
    titular = ('<section class="page apertura portadilla" id="apertura-%d" data-toc="no"><div class="ap-hoja">'
               '<span class="ap-esquina"></span><span class="ap-esquina"></span><span class="ap-esquina"></span><span class="ap-esquina"></span>'
               '<div class="ap-rotulo">Capítulo</div><div class="ap-cinta">%s</div>%s'
               '<div class="ap-nombre">%s</div>%s</div></section>\n') % (
                   numero, romano(numero), divisor % 'brote', html.escape(nombre), divisor % 'estrella')
    return lamina + titular

contenido = ''.join(apertura(k, nombre, icono) + t + '\n' for k, (nombre, icono, _, t) in enumerate(caps, 1))

autores = '<br>'.join(cfg["autores"])
titulo_portada = '<br>'.join(html.escape(w) for w in cfg["titulo"].split())
portada = ('<div id="portada"><button id="tapa" aria-label="Abrir"><span id="etiqueta"><span class="tit">%s</span></span>'
           '<span id="cara"><span class="g"><b>%s</b>%s</span></span></button>'
           '<span id="abrir">Click en el libro para abrirlo</span></div>') % (titulo_portada, html.escape(cfg["subtitulo"]), autores)

salida = f'''<!DOCTYPE html>
<html lang="es"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>{html.escape(cfg["titulo"])} · Stardew Valley</title>
<link rel="stylesheet" href="css/libro.css">
{estilo_apertura}
</head><body>
{portada}
<main class="libro">
{indice}{contenido}<button class="esq" id="eant" aria-label="Página anterior"></button><button class="esq" id="esig" aria-label="Página siguiente"></button></main>
<nav><button id="ant">◀ Anterior</button><button id="ind" aria-label="Índice">Índice</button><span id="num"></span><button id="sig">Siguiente ▶</button></nav>
<div id="zoom"><img alt=""></div>
<script src="js/libro.js"></script>
</body></html>'''
open(os.path.join(R, 'index.html'), 'w', encoding='utf8').write(salida)
print('index.html generado:', len(caps), 'capítulos,', sum(len(c[2]) for c in caps), 'páginas de contenido,', hojas, 'hojas de índice')
