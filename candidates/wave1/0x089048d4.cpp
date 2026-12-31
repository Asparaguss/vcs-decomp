extern "C" {
typedef unsigned int U; typedef unsigned short H; typedef unsigned char B;
struct Node { H link; H link2; signed char flags; B pad[3]; virtual void m1(); virtual void m2(); virtual void m3(); virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7(); virtual void m8(); virtual void m9(); virtual void m10(); virtual void m11(); virtual void m12(); virtual void m13(); };
struct Pool { B* p0; B* p1; B* p2; B* p3; H h0,h1,h2,h3; };

void leaf_089048d4(Pool* s, Node* n){
 n->m13(); n->flags &= ~1;
 bool ok1 = (n >= (Node*)s->p1 && n < (Node*)(s->p1+0x14)) ? (n != 0) : false;
 if(ok1) { n->link = s->h1; s->h1 = (H)((int)((B*)n - s->p1) / 0x14); }
 else {
  bool ok0 = (n >= (Node*)s->p0 && n < (Node*)(s->p0+0x20)) ? (n != 0) : false;
  if(ok0) { n->link = s->h0; s->h0 = (H)((int)((B*)n - s->p0) / 0x20); }
  else {
   bool ok3 = (n >= (Node*)s->p3 && n < (Node*)(s->p3+0x80)) ? (n != 0) : false;
   if(ok3) { n->link = s->h3; s->h3 = (H)((int)((B*)n - s->p3) / 0x80); }
   else { n->link = s->h2; s->h2 = (H)((int)((B*)n - s->p2) / 0x60); }
  }
 }
}
}