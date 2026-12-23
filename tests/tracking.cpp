#include "../src/tracker.hpp"
#include <iostream>
int main(){Tracker t({0,0});for(int i=1;i<=100;i++){t.predict(.5);t.observe({i*.5, i});}if((t.x.head<2>()-Eigen::Vector2d(50,100)).norm()>1 || (t.x.tail<2>()-Eigen::Vector2d(1,2)).norm()>.2){std::cerr<<"Tracking failed";return 1;}if(!t.P.allFinite()|| (t.P-t.P.transpose()).norm()>1e-8)return 2;return 0;}
