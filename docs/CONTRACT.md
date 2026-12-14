# CONTRACT (pegar entero en toda IA)
OBJETIVO: PSP-1000 (ARK-4), CPU 333MHz, ~24MB RAM usable (heap<=18MB), VRAM 4MB, 480x272.
Lenguaje: C99/gnu99, pspdev, Makefile PSPSDK. Sin C++. Sin malloc en el bucle (usar arena).
Rendimiento: 30fps exploracion, <=20k tris/frame; bosses <=8k tris; personajes 1.5k-5k tris.
Mundo: Y arriba, metros, float, radianes. Paso fijo: DT=1/30 (common/types.h), PI_F.
Convencion de angulos: yaw mira hacia f=(sin yaw,0,-cos yaw); derecha=(cos yaw,0,sin yaw).
Tipos (src/common/types.h): Vec3{x,y,z}; Mat4=float[16] column-major; u8/u16/u32 de psptypes.h.
Vertice: Vtx{float u,v; u32 color(ABGR); float x,y,z;} fmt GFX_VTX_FMT. Mesh{Vtx*v;u16*i;u32 nv,ni;}.
Formato .pmesh (little endian): "PMSH",u32 nv,u32 ni,u32 0 (cabecera 16B); nv*Vtx(24B); relleno a 16B; ni*u16. UV: v hacia abajo.
Winding de modelos: CCW visto desde fuera (culling se activara con GU_CCW).
Texturas: .ptex = "PTEX",u16 w,u16 h,u8 fmt(0=CLUT8),u8 swizzled(1),u16 stride,u32 0 (16B); 256*u32 ABGR; datos swizzled (bloques 16x8). w,h potencia de 2 <=256.
  Tex{pix,clut,w,h,stride,fmt,swizzled}; TEX_CLUT8/TEX_5650/TEX_8888. Cargar: src/core/assets.h (pmesh_load, ptex_load).
  Texturas <=256x256, atlas por zona, ~2.5MB de VRAM para texturas (streaming desde RAM).
Look objetivo: textura * color de vertice (luz horneada) + niebla + cielo en domo + sombra blob.
API congelada (no cambiar firmas):
 gfx.h: int gfx_init(void); void gfx_set_fps(int); void gfx_begin(void); void gfx_camera(Vec3 eye,Vec3 at);
   void gfx_draw_mesh(const Mesh*,const Mat4*); void gfx_fog(float near,float far,u32 col);
   void gfx_hud_rect(int x,int y,int w,int h,u32 col); void gfx_hud_text(int x,int y,u32 col,const char*s);
   void gfx_tex_bind(const Tex*); void gfx_end(void);
 input.h: Pad{float lx,ly,rx,ry;u32 down,pressed;}; void input_init(void); void input_poll(Pad*);
 world.h: void world_init(void); float world_height(float x,float z); int world_collide(Vec3*pos,float radius);
   void world_update(Vec3 center); void world_draw(void);
 player.h: Player{...}; player_init(Player*); player_update(Player*,const Pad*,float cam_yaw,int locked,const Vec3*target);
 camera.h: Camera{yaw,pitch,dist,eye,at}; camera_init(Camera*); camera_update(Camera*,const Pad*,const Vec3*pp,int locked,const Vec3*target);
 combat.h / attack.h: ver los headers en src/combat/ (API congelada; los .c los escribe quien tenga la tarea).
 boss / enemigos / loot: definidos por datos en data/ (esquemas se fijan en Fases 2-3).
Reglas: prefijo por modulo, un .h + un .c por modulo, includes solo de common/types.h y .h publicos,
 sin globales publicos, comentarios minimos, tocar solo tu carpeta, responder solo con archivos (// FILE: ruta).
