# CONTRACT (pegar entero en toda IA)
OBJETIVO: PSP-1000 (ARK-4), CPU 333MHz, ~24MB RAM usable (heap<=18MB), VRAM 4MB, 480x272.
Lenguaje: C99/gnu99, pspdev, Makefile PSPSDK. Sin C++. Sin malloc en el bucle (usar arena).
Rendimiento: 30fps exploracion, <=20k tris/frame; bosses <=8k tris; personajes 1.5k-5k tris.
Mundo: Y arriba, metros, float, radianes. Paso fijo DT=1/30.
Tipos (src/common/types.h): Vec3{x,y,z}; Mat4=float[16] column-major; u8/u16/u32 de psptypes.h.
Vertice: Vtx{float u,v; u32 color(ABGR); float x,y,z;} fmt GFX_VTX_FMT. Mesh{Vtx*v;u16*i;u32 nv,ni;}.
Formato .pmesh: "PMSH",u32 nv,u32 ni, nv*Vtx, ni*u16 (little endian), datos alineados a 16.
Texturas (Fase 1+): .ptex "PTEX",u16 w,h,u8 fmt(0=CLUT8,1=5650),pad, [paleta 256*u32], datos swizzled.
  Texturas <=256x256, atlas por zona, VRAM libre para texturas ~2.5MB (streaming desde RAM).
Look objetivo: textura * color de vertice (luz horneada) + niebla + cielo en domo + sombra blob.
API congelada (no cambiar firmas):
 gfx.h: int gfx_init(void); void gfx_set_fps(int); void gfx_begin(void); void gfx_camera(Vec3 eye,Vec3 at);
   void gfx_draw_mesh(const Mesh*,const Mat4*); void gfx_fog(float near,float far,u32 col);
   void gfx_hud_rect(int x,int y,int w,int h,u32 col); void gfx_end(void);  (gfx_hud_text: Fase 1)
 input.h: Pad{float lx,ly,rx,ry;u32 down,pressed;}; void input_init(void); void input_poll(Pad*);
 world.h: float world_height(float x,float z); int world_collide(Vec3*pos,float radius);
   void world_update(Vec3 center); void world_draw(void);
 combat.h: Hurtbox{Vec3 pos;float r;}; Hitbox{Vec3 a,b;float r;int dmg,poise;}
 boss.h / enemigos / loot: definidos por datos en data/ (esquemas se fijan en Fases 2-3).
Reglas: prefijo por modulo, un .h + un .c por modulo, includes solo de common/types.h y .h publicos,
 sin globales publicos, comentarios minimos, tocar solo tu carpeta, responder solo con archivos (// FILE: ruta).
