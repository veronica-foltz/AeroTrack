#include <vector>
#include "../src/tracker.hpp"
#include <array>
#include <random>
#include <cmath>
#include <emscripten/emscripten.h>
struct Plane { Eigen::Vector2d p,v; Tracker t; Plane(double a):p(65*cos(a),65*sin(a)),v(.18*cos(a+1.8),.18*sin(a+1.8)),t(p){} };
static std::vector<Plane> planes;
static std::mt19937 rng(42);
static std::normal_distribution<double> noise(0,.25);
static double elapsed=0;
extern "C" {
EMSCRIPTEN_KEEPALIVE void init(){planes.clear();rng.seed(42);elapsed=0;for(int i=0;i<12;i++)planes.emplace_back(i*0.5235987756);}
EMSCRIPTEN_KEEPALIVE void step(double dt){elapsed+=dt;for(auto &a:planes){a.p+=a.v*dt;if(a.p.norm()>90&&a.p.dot(a.v)>0){Eigen::Vector2d n=a.p.normalized();a.v-=2*a.v.dot(n)*n;}a.t.predict(dt);}if(elapsed>=.5){elapsed=0;for(auto &a:planes)a.t.observe(a.p+Eigen::Vector2d(noise(rng),noise(rng)));}}
EMSCRIPTEN_KEEPALIVE double field(int i,int j){return planes.at(i).t.x[j];}
}
