(() => {
const $ = i => document.getElementById(i);
const ancho = matchMedia('(min-aspect-ratio:1001/1000)');
let p = [], a = 0;

/* ---------- ajuste de tamaños ---------- */
function ratio(el) {
  if (el.tagName === 'svg') { const v = el.viewBox && el.viewBox.baseVal; return v && v.height ? v.width / v.height : 1.6; }
  return el.naturalWidth / el.naturalHeight || 1.6;
}
function medir(el, alto) {
  const w = el.closest('.page').clientWidth - 14 - (el.tagName === 'svg' ? 30 : 0);
  el.style.width = Math.floor(Math.min(w, alto * ratio(el))) + 'px';
}
function ajustar(e) {
  if (!e.classList.contains('ver')) return;
  e.style.fontSize = '';
  if (e.classList.contains('indice-pg')) return;
  const H = e.clientHeight;
  const im = [...e.querySelectorAll('.shot:not(.falta) img')];
  const dg = [...e.querySelectorAll('.diagrama svg')];
  if (e.classList.contains('fotos')) im.forEach(i => medir(i, H * (im.length > 1 ? .37 : .7))); else im.forEach(i => medir(i, H * .45));
  dg.forEach(s => medir(s, H * (e.classList.contains('fotos') ? .72 : .5)));
  const sobra = () => e.scrollHeight > e.clientHeight + 2;
  let t = parseFloat(getComputedStyle(e).fontSize); const min = t * .82;
  while (sobra() && t > min) { t -= .5; e.style.fontSize = t + 'px'; }
}
/* capturas (.shot) que no entran junto al texto pasan a una página propia */
function repartir() {
  p.filter(e => !e.classList.contains('indice-pg')).forEach(e => {
    const f = [...e.querySelectorAll('.shot:not(.falta)')].filter(x => x.querySelector('img') && x.querySelector('img').naturalWidth);
    if (!f.length) return;
    const era = e.classList.contains('ver'); e.classList.add('ver'); ajustar(e);
    const no = f.length > 1 || e.scrollHeight > e.clientHeight + 2; if (!era) e.classList.remove('ver'); if (!no) return;
    const h = e.querySelector('h2'); let ult = e;
    for (let k = 0; k < f.length; k += 2) {
      const n = document.createElement('section'); n.className = 'page fotos';
      if (h) n.appendChild(h.cloneNode(true));
      f.slice(k, k + 2).forEach(x => n.appendChild(x)); ult.after(n); p.splice(p.indexOf(ult) + 1, 0, n); ult = n;
    }
  });
}
function componer() {
  document.querySelectorAll('.relleno').forEach(e => e.remove());
  paginarIndice();
  p = [...document.querySelectorAll('.page')];
  alinear();
  document.querySelectorAll('a[href^="#"]').forEach(l => {
    const d = l.hash && $(l.hash.slice(1)), b = l.querySelector('b:last-child');
    if (d && b && /^\d+$/.test(b.textContent)) b.textContent = p.indexOf(d) + 1;
  });
}
let capitulos;
function paginarIndice() {
  const viejas = [...document.querySelectorAll('.indice-pg')];
  if (!viejas.length) return;
  capitulos = capitulos || [...document.querySelectorAll('.indice-pg .capitulo')].map(c => (
    { titulo: c.querySelector('h4'), links: [...c.querySelectorAll(':scope > a')] }
  ));
  const libro = viejas[0].parentNode, siguiente = viejas[viejas.length - 1].nextElementSibling;
  viejas.forEach(e => e.remove());
  const hojas = [];
  let hoja, lista, bloque;
  const sobra = () => hoja.scrollHeight > hoja.clientHeight + 1;
  const nuevaHoja = () => {
    if (hoja) hoja.classList.remove('ver');
    hoja = document.createElement('section'); hoja.className = 'page indice-pg ver';
    hoja.innerHTML = '<h2>Índice</h2><div class="indice-n"></div>';
    lista = hoja.lastChild; libro.insertBefore(hoja, siguiente);
    hojas.push(hoja); hoja.id = 'indice-' + hojas.length;
  };
  const nuevoBloque = (titulo, sigue) => {
    bloque = document.createElement('div'); bloque.className = sigue ? 'capitulo sigue' : 'capitulo';
    bloque.appendChild(titulo.cloneNode(true)); lista.appendChild(bloque);
  };
  nuevaHoja();
  capitulos.forEach(({ titulo, links }) => {
    nuevoBloque(titulo, false);
    if (sobra() && lista.children.length > 1) { bloque.remove(); nuevaHoja(); nuevoBloque(titulo, false); }
    let puestos = 0, empezado = false;
    links.forEach(l => {
      bloque.appendChild(l);
      if (sobra() && (puestos || lista.children.length > 1)) {
        l.remove();
        if (!puestos) bloque.remove();
        empezado = empezado || puestos > 0;
        nuevaHoja(); nuevoBloque(titulo, empezado); bloque.appendChild(l);
        puestos = 0;
      }
      puestos++;
    });
  });
  hoja.classList.remove('ver');
}
function alinear() {
  p.filter(e => e.classList.contains('lamina')).forEach(l => {
    const i = p.indexOf(l);
    if (i % 2 === 0) return;
    const n = document.createElement('section');
    n.className = 'page apertura relleno';
    l.before(n); p.splice(i, 0, n);
  });
}

/* ---------- zoom de diagramas y capturas ---------- */
const zoom = $('zoom');
const estadoZoom = {
  vista: null, contenido: null, nivel: null,
  escala: 1, x: 0, y: 0, baseAncho: 0, baseAlto: 0,
  arrastrando: false, inicioX: 0, inicioY: 0, origenX: 0, origenY: 0
};

function prepararZoom() {
  zoom.innerHTML =
    '<div class="zoom-marco">' +
      '<div class="zoom-barra">' +
        '<button type="button" data-zoom="menos" aria-label="Alejar">-</button>' +
        '<span class="zoom-nivel">100%</span>' +
        '<button type="button" data-zoom="mas" aria-label="Acercar">+</button>' +
        '<button type="button" data-zoom="ajustar">Ajustar</button>' +
        '<button type="button" data-zoom="cerrar" aria-label="Cerrar" title="Cerrar (Esc)">' +
          '<svg viewBox="0 0 9 9" aria-hidden="true" shape-rendering="crispEdges">' +
            '<rect x="1" y="1" width="2" height="1" fill="currentColor"/><rect x="6" y="1" width="2" height="1" fill="currentColor"/>' +
            '<rect x="1" y="2" width="3" height="1" fill="currentColor"/><rect x="5" y="2" width="3" height="1" fill="currentColor"/>' +
            '<rect x="2" y="3" width="5" height="1" fill="currentColor"/>' +
            '<rect x="3" y="4" width="3" height="1" fill="currentColor"/>' +
            '<rect x="2" y="5" width="5" height="1" fill="currentColor"/>' +
            '<rect x="1" y="6" width="3" height="1" fill="currentColor"/><rect x="5" y="6" width="3" height="1" fill="currentColor"/>' +
            '<rect x="1" y="7" width="2" height="1" fill="currentColor"/><rect x="6" y="7" width="2" height="1" fill="currentColor"/>' +
          '</svg>' +
        '</button>' +
      '</div>' +
      '<div class="zoom-vista"><div class="zoom-contenido"></div></div>' +
    '</div>';

  estadoZoom.vista = zoom.querySelector('.zoom-vista');
  estadoZoom.contenido = zoom.querySelector('.zoom-contenido');
  estadoZoom.nivel = zoom.querySelector('.zoom-nivel');

  zoom.querySelector('[data-zoom="menos"]').addEventListener('click', () => escalarZoom(0.8));
  zoom.querySelector('[data-zoom="mas"]').addEventListener('click', () => escalarZoom(1.25));
  zoom.querySelector('[data-zoom="ajustar"]').addEventListener('click', ajustarZoom);
  zoom.querySelector('[data-zoom="cerrar"]').addEventListener('click', cerrarZoom);
  zoom.addEventListener('click', e => { if (!e.target.closest('.zoom-marco')) cerrarZoom(); });

  estadoZoom.vista.addEventListener('pointerdown', e => {
    if (e.button !== 0) return;
    estadoZoom.arrastrando = true;
    estadoZoom.inicioX = e.clientX;
    estadoZoom.inicioY = e.clientY;
    estadoZoom.origenX = estadoZoom.x;
    estadoZoom.origenY = estadoZoom.y;
    estadoZoom.vista.setPointerCapture(e.pointerId);
    estadoZoom.vista.classList.add('arrastrando');
    e.preventDefault();
  });
  estadoZoom.vista.addEventListener('pointermove', e => {
    if (!estadoZoom.arrastrando) return;
    estadoZoom.x = estadoZoom.origenX + (e.clientX - estadoZoom.inicioX);
    estadoZoom.y = estadoZoom.origenY + (e.clientY - estadoZoom.inicioY);
    aplicarTransformacion();
  });
  const terminarArrastre = e => {
    if (!estadoZoom.arrastrando) return;
    estadoZoom.arrastrando = false;
    estadoZoom.vista.classList.remove('arrastrando');
    try { estadoZoom.vista.releasePointerCapture(e.pointerId); } catch (err) {}
  };
  estadoZoom.vista.addEventListener('pointerup', terminarArrastre);
  estadoZoom.vista.addEventListener('pointercancel', terminarArrastre);

  estadoZoom.vista.addEventListener('wheel', e => {
    e.preventDefault();
    const r = estadoZoom.vista.getBoundingClientRect();
    escalarZoom(e.deltaY < 0 ? 1.15 : 1 / 1.15, e.clientX - r.left, e.clientY - r.top);
  }, { passive: false });
}

function aplicarTransformacion() {
  estadoZoom.contenido.style.transform =
    'translate(' + estadoZoom.x + 'px,' + estadoZoom.y + 'px)';
  const el = estadoZoom.contenido.firstElementChild;
  if (el && estadoZoom.baseAncho && estadoZoom.baseAlto) {
    el.style.width = (estadoZoom.baseAncho * estadoZoom.escala) + 'px';
    el.style.height = (estadoZoom.baseAlto * estadoZoom.escala) + 'px';
  }
  estadoZoom.nivel.textContent = Math.round(estadoZoom.escala * 100) + '%';
}

function escalarZoom(factor, centroX, centroY) {
  if (!estadoZoom.vista) return;
  const r = estadoZoom.vista.getBoundingClientRect();
  const cx = centroX === undefined ? r.width / 2 : centroX;
  const cy = centroY === undefined ? r.height / 2 : centroY;
  const nueva = Math.min(8, Math.max(0.15, estadoZoom.escala * factor));
  if (nueva === estadoZoom.escala) return;
  estadoZoom.x = cx - (cx - estadoZoom.x) * (nueva / estadoZoom.escala);
  estadoZoom.y = cy - (cy - estadoZoom.y) * (nueva / estadoZoom.escala);
  estadoZoom.escala = nueva;
  aplicarTransformacion();
}

function ajustarZoom() {
  if (!estadoZoom.vista || !estadoZoom.baseAncho || !estadoZoom.baseAlto) return;
  const vw = estadoZoom.vista.clientWidth;
  const vh = estadoZoom.vista.clientHeight;
  estadoZoom.escala = Math.min(8, Math.max(0.15,
    Math.min(vw / estadoZoom.baseAncho, vh / estadoZoom.baseAlto) * 0.96));
  estadoZoom.x = (vw - estadoZoom.baseAncho * estadoZoom.escala) / 2;
  estadoZoom.y = (vh - estadoZoom.baseAlto * estadoZoom.escala) / 2;
  aplicarTransformacion();
}

function abrirZoom(tipo, datos) {
  estadoZoom.contenido.innerHTML = '';
  estadoZoom.escala = 1;
  estadoZoom.x = 0;
  estadoZoom.y = 0;

  if (tipo === 'svg') {
    estadoZoom.contenido.innerHTML = datos;
    const svg = estadoZoom.contenido.querySelector('svg');
    if (!svg) return;
    let ancho = 0, alto = 0;
    const vb = svg.viewBox && svg.viewBox.baseVal;
    if (vb && vb.width && vb.height) { ancho = vb.width; alto = vb.height; }
    else { const caja = svg.getBBox(); ancho = caja.width; alto = caja.height; }
    svg.removeAttribute('height');
    svg.style.maxWidth = 'none';
    svg.style.width = ancho + 'px';
    svg.style.height = alto + 'px';
    estadoZoom.baseAncho = ancho;
    estadoZoom.baseAlto = alto;
  } else {
    const img = document.createElement('img');
    img.alt = '';
    const actualizarTam = () => {
      estadoZoom.baseAncho = img.naturalWidth || 1000;
      estadoZoom.baseAlto = img.naturalHeight || 700;
      ajustarZoom();
    };
    img.onload = actualizarTam;
    img.src = datos;
    estadoZoom.contenido.appendChild(img);
    estadoZoom.baseAncho = img.naturalWidth || 1000;
    estadoZoom.baseAlto = img.naturalHeight || 700;
    if (img.complete && img.naturalWidth) actualizarTam();
  }

  zoom.style.display = 'flex';
  zoom.classList.add('abierto');
  document.body.classList.add('zoom-abierto');
  requestAnimationFrame(ajustarZoom);
}

function cerrarZoom() {
  zoom.classList.remove('abierto');
  zoom.style.display = 'none';
  document.body.classList.remove('zoom-abierto');
  estadoZoom.contenido.innerHTML = '';
  estadoZoom.escala = 1;
}

/* ---------- navegación ---------- */
function ir(i) {
  const n = ancho.matches ? 2 : 1;
  a = Math.max(0, Math.min(p.length - 1, i)); a -= a % n;
  p.forEach((e, j) => { e.classList.toggle('ver', j >= a && j < a + n); e.scrollTop = 0; });
  p.forEach(ajustar);
  if (n > 1) {
    const v = p.slice(a, a + n), t = Math.min(...v.map(e => parseFloat(getComputedStyle(e).fontSize)));
    if (!v.some(e => e.classList.contains('indice-pg'))) v.forEach(e => e.style.fontSize = t + 'px');
  }
  $('num').textContent = (a + 1) + (n > 1 && a + 1 < p.length ? '-' + (a + 2) : '') + ' / ' + p.length;
  $('ant').disabled = false;           // en la 1ª hoja "anterior" vuelve a la portada
  $('sig').disabled = a + n >= p.length;
}
const paso = () => ancho.matches ? 2 : 1;
const portada = $('portada');
const abrir = () => { portada.hidden = true; ir(0); };
const cerrar = () => { portada.hidden = false; $('tapa').focus(); };

$('ant').onclick = () => a === 0 ? cerrar() : ir(a - paso());
$('sig').onclick = () => ir(a + paso());
$('ind').onclick = () => ir(0);
$('eant').onclick = () => $('ant').click();
$('esig').onclick = () => $('sig').click();
$('tapa').onclick = e => { e.stopPropagation(); abrir(); };

addEventListener('keydown', e => {
  if (zoom.classList.contains('abierto')) {
    if (e.key === 'Escape') { e.preventDefault(); cerrarZoom(); }
    return;
  }
  if (!portada.hidden) { if (['ArrowRight', 'Enter', ' '].includes(e.key)) { e.preventDefault(); abrir(); } return; }
  if (e.key === 'ArrowLeft') $('ant').click();
  if (e.key === 'ArrowRight') $('sig').click();
});
document.addEventListener('click', e => {
  const l = e.target.closest('a[href^="#"]');
  if (l && l.hash && $(l.hash.slice(1))) { e.preventDefault(); ir(p.indexOf($(l.hash.slice(1)))); }
  if (zoom.classList.contains('abierto')) return;
  const lz = e.target.closest('.diagrama .lienzo');
  if (lz && lz.querySelector('svg')) {            // click en un diagrama = ampliarlo
    abrirZoom('svg', lz.innerHTML);
    return;
  }
  if (e.target.matches('.shot img')) abrirZoom('img', e.target.src);
});
function recomponer() {
  if (!listo) return;
  const actual = p[a];
  componer();
  const i = p.indexOf(actual);
  ir(i < 0 ? a : i);
}
addEventListener('resize', () => { recomponer(); if (zoom.classList.contains('abierto')) ajustarZoom(); });
ancho.onchange = recomponer;
let listo = false;

/* ---------- arranque ---------- */
async function iniciar() {
  p = [...document.querySelectorAll('.page')];
  prepararZoom();
  await document.fonts.ready;
  repartir(); componer(); listo = true; ir(0); cerrar();
}
addEventListener('load', iniciar);
})();
