numeric u;
u:=0.5cm;

vardef drawshadowed(text t) =
  fixsize(t) ;
  forsuffixes s=t :
    fill bpath.s shifted (2pt,-3pt) ;
    unfill bpath.s ;
    drawboxed(s) ;
  endfor
enddef;

vardef cerclenum (expr centre)(text texte)( text a ) =
  circleit.a(texte);
  a.c - centre = (-0.2*u,0.2*u);
  fill bpath.a withcolor 0.8white;
  drawboxed(a);
enddef;

vardef sourcelum (expr centre)(expr rayon) =
    fill fullcircle scaled rayon shifted centre withcolor (0.5,0.5,0.5);
enddef;

verbatimtex
  \def\printll#1#2{$\displaystyle{\matrix{#1\cr#2\cr}}$}
  \def\printlll#1#2#3{$\displaystyle{\matrix{#1\cr#2\cr#3\cr}}$}
  \def\printllll#1#2#3#4{$\displaystyle{\matrix{#1\cr#2\cr#3\cr#4\cr}}$}
etex
pair A,B,C,D,Ep,Es,Et,F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T,U,V,W,X,Y,Z;

wi:=10;
                % width  in units u   
he:=9;
                 % height in units u
hoehe:=he*u;
           % height
breite:=wi*u;
          % width
transform t, Pxy, Txy;
 
pair P[];
path p[];

P0=(3.2, 2.2)*u;
P1=(-.6, -.4)/1.5;

t:=identity
scaled u
shifted P0;

P1=(1,0)transformed Pxy;
(1,0)=(0,1)transformed Pxy;
(0,0)=(0,0)transformed Pxy;
Txy:=Pxy transformed t;
	     	   
vardef getPixel(expr SpaceVector) =
  (redpart SpaceVector, greenpart SpaceVector)
  transformed Txy
  shifted (0, u*bluepart SpaceVector)  
enddef;

def draw_angle(expr A, O, B, n) =
  draw_angle_(A,O,B,16mm);
  if n>1 : draw_angle_(A,O,B,4.5mm); fi;
  if n>2 : draw_angle_(A,O,B,4mm);   fi;
  if n>3 : draw_angle_(A,O,B,5.5mm); fi;
enddef;
def draw_angle_(expr A,O,B,d) =
  draw (O + d*unitvector(A-O))
  { d*unitvector(A-O) rotated 90 }
  ..
  { d*unitvector(B-O) rotated 90 }
  (O + d*unitvector(B-O));
enddef;

beginfig(1)
  A = getPixel((0, 0, 0));
  B = getPixel((0, 10, 10));
  C = (A+B)/3;
  
  Ep = getPixel((10, 0,  0));
  Es = getPixel((10, 10, 0));
  Et = getPixel(( 0, 10, 0));
  label.rt (btex $surface$ etex, Et);

  G = getPixel((0, 0, 3.));
  
  fill fullcircle scaled 9 shifted A withcolor (0.5,0.5,0.5);
  label.urt (btex $Sommet$ etex, A);
  draw A--Ep--Es--Et--cycle withcolor (0.,0.,0.) withpen pencircle scaled 2pt;
  
  H = getPixel((0, 7., 4.));
  I = getPixel((0, 7., 9.));
  J = getPixel((0,11., 7.));
  
  fill fullcircle scaled 9 shifted B withcolor (1.,1.0,0.0);
  label.urt (btex $Li_{pos}$ etex, B);
  
  drawarrow B--H withcolor (1.,1.,0.);
  label.lrt (btex $\vec{Li_{dir}}$ etex, H);
  
  draw B--I withcolor (1.,1.,0.);
  draw B--J withcolor (1.,1.,0.);
  draw_angle ( H, B, J, 1 );
  label.lrt (btex $Li_{cutoff}$ etex, J);
  
  path v;
  v = B..A;
  V := B + 2cm*unitvector(direction 0  of v);
  drawarrow B--V withcolor (0.,0.,1.);
  label.lrt (btex $\vec{v}$ etex, V);

  path n;
  n = A..G;
  N := A + 2cm*unitvector(direction 0  of n);
  drawarrow A--N withcolor (1.,0.,0.);
  label.urt (btex $\vec{n}$ etex, N);
  
  % Sommet lumière
  path l;
  l = A..B;
  L := A + 2cm*unitvector(direction 0  of l);
  drawarrow A--L withcolor (0.,0.,1.);
  label.lrt (btex $\vec{L}=-\vec{v}$ etex, L);

  % Observateur
  O = getPixel((0, -3, 7));
  fill fullcircle scaled 9 shifted O withcolor (0.5,0.5,0.5);
  label.ulft (btex $Observateur$ etex, O);
  path o;
  o = A..O;
  W := A + 2cm*unitvector(direction 0  of o);
  drawarrow A--W withcolor (0.,0.,1.);
  label.lft (btex $\vec{V}$ etex, (A+W)/2);
  
  % vue locale L+V
  X := W + 2cm*unitvector(B-A);
  drawarrow A--X withcolor (0.,0.,1.);
  label.ulft (btex $\vec{S}$ etex, (A+X)*2/3);

  
  draw A--B withcolor (0.5,0.5,0.5);
  label.lft (btex $d$ etex, (A+B)/2);
  
  
%   label.rt (btex $surface$ etex, Et);
%   drawarrow A--G withcolor (1.,0.,0.);
%   label.lft (btex $\vec{n}$ etex, G);

% %  
% %  label.urt (btex $spot$ etex, B);
  
%   
  
%   % draw getPixel((0, 0, 0)) withpen pencircle scaled 4;
  
endfig;

end;