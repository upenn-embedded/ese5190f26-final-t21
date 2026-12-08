
const $ = (s, root=document) => root.querySelector(s);
const $$ = (s, root=document) => [...root.querySelectorAll(s)];
const menuBtn = $('#mobile-menu');
menuBtn?.addEventListener('click',()=>{const nav=$('#nav-links'); const open=nav.classList.toggle('open'); menuBtn.setAttribute('aria-expanded',String(open));});
$$('#nav-links a').forEach(a=>a.addEventListener('click',()=>{$('#nav-links')?.classList.remove('open');menuBtn?.setAttribute('aria-expanded','false')}));
$$('[data-tab]').forEach(button=>button.addEventListener('click',()=>{
  $$('[data-tab]').forEach(b=>b.setAttribute('aria-selected',String(b===button)));
  $$('.req-panel').forEach(p=>p.classList.toggle('table-hidden',p.id!==button.dataset.tab));
}));
const lightbox=$('#lightbox');
$$('.gallery-item').forEach(item=>item.addEventListener('click',()=>{const photo=$('img',item); $('#lightbox-img').src=photo.src;$('#lightbox-img').alt=photo.alt;lightbox.classList.add('open');lightbox.setAttribute('aria-hidden','false');document.body.style.overflow='hidden'}));
function closeLightbox(){lightbox.classList.remove('open');lightbox.setAttribute('aria-hidden','true');$('#lightbox-img').removeAttribute('src');document.body.style.overflow=''}
lightbox?.addEventListener('click',closeLightbox);
$('#lightbox-close')?.addEventListener('click',closeLightbox);
document.addEventListener('keydown',e=>{if(e.key==='Escape')closeLightbox()});
