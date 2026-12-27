/* Native, alpha-composited icon panels. No game graphics are bundled. */
typedef struct{U32*p;int w,h;} Canvas;
static void rectPixels(Canvas*c,int x,int y,int w,int h,U32 color){if(x<0){w+=x;x=0;}if(y<0){h+=y;y=0;}if(x+w>c->w)w=c->w-x;if(y+h>c->h)h=c->h-y;if(w<=0||h<=0)return;for(int j=y;j<y+h;j++)for(int k=x;k<x+w;k++)c->p[(size_t)j*c->w+k]=color;}
static void framePixels(Canvas*c,int x,int y,int w,int h,U32 color,int t){rectPixels(c,x,y,w,t,color);rectPixels(c,x,y+h-t,w,t,color);rectPixels(c,x,y,t,h,color);rectPixels(c,x+w-t,y,t,h,color);}
static void iconPixels(Canvas*c,IconImage*i,int x,int y,int w,int h){if(!i||!i->p||w<=0||h<=0)return;int dw=w,dh=h;if((U64)w*i->h>(U64)h*i->w)dw=(int)((U64)h*i->w/i->h);else dh=(int)((U64)w*i->h/i->w);if(dw<1)dw=1;if(dh<1)dh=1;x+=(w-dw)/2;y+=(h-dh)/2;
 for(int j=0;j<dh;j++)for(int k=0;k<dw;k++){int xx=x+k,yy=y+j;if(xx<0||xx>=c->w||yy<0||yy>=c->h)continue;U32 v=i->p[(size_t)((U64)j*i->h/dh)*i->w+(U64)k*i->w/dw];U32*dst=c->p+(size_t)yy*c->w+xx;*dst=blendPixel(*dst,v);}}
static void panelText(H dc,const char*s,int x,int y,int w,int h,U32 color){W buf[100];wide(s,buf,100);RECT r={x,y,x+w,y+h};__imp_SetBkMode(dc,1);__imp_SetTextColor(dc,color);__imp_DrawTextW(dc,buf,-1,&r,0x1|0x4|0x20|0x8000);}
static void paintIconPanel(H hwnd){PAINT ps;H dc=__imp_BeginPaint(hwnd,&ps);RECT r;__imp_GetClientRect(hwnd,&r);int w=r.right,h=r.bottom;int grid=hwnd==gridView;int valid=ready&&selected>=0&&category==4;Canvas c={0,w,h};
 if(w<=0||h<=0||w>2000||h>1000)goto done;c.p=alloc((size_t)w*h*4);if(!c.p)goto done;rectPixels(&c,0,0,w,h,0x151c21);
 int cw=w/14,ch=h/9;Character*chr=valid?doc.chars+selected:0;int fallback[126]={0};
 if(grid&&cw>0&&ch>0){
 for(int y=0;y<9;y++)for(int x=0;x<14;x++){rectPixels(&c,x*cw+1,y*ch+1,cw-2,ch-2,0x263036);if(x==gx&&y==gy)framePixels(&c,x*cw,y*ch,cw,ch,0x6cc5d0,2);}
 if(chr)for(size_t j=0;j<chr->ni;j++){Item*t=chr->items+j;unsigned id=t->f[IID].value,u=t->f[IX].value,v=t->f[IY].value,iw=t->f[IW].value,ih=t->f[IH].value;if(!id||u>=14||v>=9||!iw||!ih||iw>14-u||ih>9-v)continue;int x=u*cw,y=v*ch,ww=iw*cw,hh=ih*ch;
 ItemDef*d=findDef(id);U32 edge=d&&d->quest?0x58b6c9:d&&d->rarity?0xbc9360:0x65767c;U32 bg=d&&d->quest?0x243c43:d&&d->rarity?0x3d3427:0x343e40;rectPixels(&c,x+1,y+1,ww-2,hh-2,bg);IconImage*image=getItemIcon(id);if(image)iconPixels(&c,image,x+3,y+3,ww-6,hh-6);else fallback[v*14+u]=1;framePixels(&c,x+1,y+1,ww-2,hh-2,(int)j==selectedItem?0xffd47c:edge,(int)j==selectedItem?3:1);}
 }else if(!grid){framePixels(&c,0,0,w,h,0x627276,1);ItemDef*d=valid?chosenDef():0;IconImage*image=d?getItemIcon(d->id):0;if(image)iconPixels(&c,image,4,4,w-8,h-8);else fallback[0]=1;}
 BITMAPINFO info={40,w,-h,1,32,0,0,0,0,0,0};__imp_StretchDIBits(dc,0,0,w,h,0,0,w,h,c.p,&info,0,0x00cc0020);release(c.p);
 __imp_SelectObject(dc,__imp_GetStockObject(17));
 if(grid&&chr){for(size_t j=0;j<chr->ni;j++){Item*t=chr->items+j;unsigned id=t->f[IID].value,u=t->f[IX].value,v=t->f[IY].value,iw=t->f[IW].value,ih=t->f[IH].value;if(!id||u>=14||v>=9||!iw||!ih||iw>14-u||ih>9-v||!fallback[v*14+u])continue;char s[20];ustr(id,s);panelText(dc,s,u*cw+2,v*ch+1,iw*cw-4,ih*ch-2,0xdce7ea);}}
 else if(!grid&&fallback[0])panelText(dc,"No icon",0,0,w,h,0xc1ced2);
 done:__imp_EndPaint(hwnd,&ps);}
/* Owner-drawn catalog rows show thumbnails before the user chooses the item. */
static void paintCatalogChoice(DRAWITEM*d){int w=d->rect.right-d->rect.left,h=d->rect.bottom-d->rect.top;if(w<1||h<1||w>1000||h>100)return;Canvas c={alloc((size_t)w*h*4),w,h};if(!c.p)return;
 U32 bg=(d->state&1)?0x35576a:0xf2f4f4;rectPixels(&c,0,0,w,h,bg);char title[180]="Choose an item";ItemDef*def=0;
 if(d->item<(unsigned)itemMapCount){def=defs+itemMap[d->item];char id[20];ustr(def->id,id);cp(title,id,sizeof title);app(title," - ",sizeof title);app(title,def->name,sizeof title);if(def->quest)app(title," [quest]",sizeof title);}
 if(def){rectPixels(&c,2,1,30,h-2,0x253036);framePixels(&c,2,1,30,h-2,0x65767c,1);IconImage*i=getItemIcon(def->id);if(i)iconPixels(&c,i,4,3,26,h-6);}
 BITMAPINFO info={40,w,-h,1,32,0,0,0,0,0,0};__imp_StretchDIBits(d->dc,d->rect.left,d->rect.top,w,h,0,0,w,h,c.p,&info,0,0x00cc0020);release(c.p);
 H oldFont=__imp_SelectObject(d->dc,__imp_GetStockObject(17));int oldMode=__imp_SetBkMode(d->dc,1);unsigned oldColor=__imp_SetTextColor(d->dc,(d->state&1)?0xf5f5f5:0x202020);RECT r=d->rect;r.left+=37;r.right-=3;W text[180];wide(title,text,180);__imp_DrawTextW(d->dc,text,-1,&r,0x4|0x20|0x8000);
 if(def&&!getItemIcon(def->id))panelText(d->dc,"?",d->rect.left+2,d->rect.top+1,30,h-2,0xdce7ea);__imp_SetBkMode(d->dc,oldMode);__imp_SetTextColor(d->dc,oldColor);if(oldFont)__imp_SelectObject(d->dc,oldFont);}
static LRESULT API iconPanelProc(H hwnd,unsigned m,WPARAM w,LPARAM l){if(m==0x14)return 1;if(m==0x0f){paintIconPanel(hwnd);return 0;}if(m==0x201&&hwnd==gridView&&ready&&selected>=0&&category==4){RECT r;__imp_GetClientRect(hwnd,&r);int x=(short)(l&0xffff),y=(short)((l>>16)&0xffff),cw=r.right/14,ch=r.bottom/9;if(cw>0&&ch>0&&x>=0&&y>=0&&x<cw*14&&y<ch*9){gx=x/cw;gy=y/ch;int j=gridFind(doc.chars+selected,gx,gy);if(j>=0)selectedItem=j;paintGrid();}return 0;}return __imp_DefWindowProcW(hwnd,m,w,l);}
