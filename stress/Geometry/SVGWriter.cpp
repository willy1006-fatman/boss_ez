#define ABS
#include "geo.h"
#include "../../codebook/Geometry/SVGWriter.cpp"
int main() {
  string f = "build/svg_test.svg";
  { SVG s(f, 0, 0, 10, 10); s.line(0, 0, 3, 4); s.color("blue"); s.circle(1, 2, 3.5); s.text(1, 1, "hi"); }
  ifstream in(f); stringstream ss; ss << in.rdbuf(); string o = ss.str();
  CHECK(o.find("viewBox='0 -10 10 10'") != string::npos, << o);
  CHECK(o.find("<line x1='0' y1='0' x2='3' y2='-4' stroke='red'/>") != string::npos, << o);
  CHECK(o.find("<circle cx='1' cy='-2' r='3.5' stroke='blue' fill='none'/>") != string::npos, << o);
  CHECK(o.find(">hi</text>") != string::npos && o.ends_with("</svg>\n"), << o);
  return report();
}
