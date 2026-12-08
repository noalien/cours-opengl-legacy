set nokey
set title ""
set angles degrees
show angles

set terminal postscript enhanced 
set output "repere3d-M.ps"

unset label
# set xlabel "Axe Ox" -63,-3 textcolor lt 1
# set ylabel "Axe Oy"  10, 10 textcolor lt 2
# set zlabel "Axe Oz"  14, 15 textcolor lt 3

set xrange [0:1]
set yrange [0:1]
set zrange [0:1]

unset xtics
unset ytics
unset ztics

set ticslevel 0

# set xzeroaxis lt 1 lw 3
unset xzeroaxis
unset x2zeroaxis
# set yzeroaxis lt 2 lw 3
unset yzeroaxis
unset y2zeroaxis

unset border
unset grid

set arrow 1 from graph 0,0,0 to 0,0,1 lt 1 lc 0 lw 3
show arrow 1
set arrow 2 from graph 0,0,0 to 0,1,0 lt 1 lc 0 lw 3
show arrow 2
set arrow 3 from graph 0,0,0 to 1,0,0 lt 1 lc 0 lw 3
show arrow 3


set arrow 4 from graph 0,0,0 to 0.1,0,0 lt 1 lc 1 lw 3
set arrow 5 from graph 0,0,0 to 0,0.1,0 lt 1 lc 2 lw 3
set arrow 6 from graph 0,0,0 to 0,0,0.1 lt 1 lc 3 lw 3


set arrow 7 from graph 0.8,0.8,0.8 to 0.,0.8,0.8 lt 2 lc 0 lw 2
set arrow 8 from graph 0.8,0.8,0.8 to 0.8,0.8,0. lt 2 lc 0 lw 2
set arrow 9 from graph 0.8,0.8,0.8 to 0.8,0.,0.8 lt 2 lc 0 lw 2

set arrow 10 from graph 0.8,0.8,0. to 0.8,0.,0. lt 2 lc 0 lw 2
set arrow 11 from graph 0.8,0.8,0. to 0.,0.8,0. lt 2 lc 0 lw 2

set arrow 12 from graph 0.,0.8,0.8 to 0.,0.,0.8 lt 2 lc 0 lw 2
set arrow 13 from graph 0.,0.8,0.8 to 0.,0.8,0. lt 2 lc 0 lw 2

set arrow 14 from graph 0.8,0.,0.8 to 0.8,0.,0. lt 2 lc 0 lw 2
set arrow 15 from graph 0.8,0.,0.8 to 0.,0.,0.8 lt 2 lc 0 lw 2

set label "Ox" at graph 1.06, 0., 0. textcolor lt 1
set label "Oy" at graph 0., 1.01, 0. textcolor lt 2
set label "Oz" at graph 0., 0., 1.04 textcolor lt 3

set label "i" at graph 0.1, 0, 0.05   textcolor lt 1
set label "j" at graph 0., 0.1, 0.05  textcolor lt 2
set label "k" at graph 0.06, 0., 0.11 textcolor lt 3

set label "M" at graph 0.83, 0.8, 0.88  textcolor lt 3

set label "x" at graph 0.8, -0.05, 0.  textcolor  lt 3
set label "y" at graph -0.07, 0.78, 0.  textcolor lt 3
set label "z" at graph 0., 0.02, 0.85  textcolor  lt 3

set label "Hy" at graph 0.9, 0., 0.84  textcolor  lt 3
set label "Hz" at graph 0.82, 0.84, 0.  textcolor lt 3
set label "Hx" at graph 0., 0.8, 0.85  textcolor  lt 3

set label "O" at graph 0, 0.005, 0.03 textcolor lt 0

set view 60,120,1
show view
splot "points-M.dat"
