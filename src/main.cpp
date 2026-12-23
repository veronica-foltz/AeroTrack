#include <SFML/Graphics.hpp>
#include "tracker.hpp"
#include <random>
#include <vector>
#include <deque>
#include <cmath>
#include <algorithm>
#include <string>
struct Aircraft {
 Eigen::Vector2d p,v; Tracker track; std::deque<Eigen::Vector2d> history;
 double altitude;
 Aircraft(Eigen::Vector2d a,Eigen::Vector2d b,double h):p(a),v(b),track(a),altitude(h){}
};
int main(){
 sf::RenderWindow w(sf::VideoMode(1000,800),"AeroTrack");
 w.setFramerateLimit(60);
 sf::Font font;
 bool hasFont=false;
 for(auto path:{"assets/DejaVuSans.ttf","/System/Library/Fonts/Supplemental/Arial.ttf","/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf","C:/Windows/Fonts/arial.ttf"}) if(font.loadFromFile(path)){hasFont=true;break;}
 std::mt19937 rng(42); std::normal_distribution<double> noise(0,2);
 std::vector<Aircraft> aircraft;
 for(int i=0;i<12;i++){double a=i*0.5236; aircraft.emplace_back(Eigen::Vector2d(65*cos(a),65*sin(a)),Eigen::Vector2d(3*cos(a+1.8),3*sin(a+1.8)),9000+i*1300);}
 double speed=1,range=100,angle=0,elapsed=0; bool paused=false;
 sf::Clock clock;
 while(w.isOpen()){
 sf::Event e; while(w.pollEvent(e)){
 if(e.type==sf::Event::Closed)w.close();
 if(e.type==sf::Event::KeyPressed){
 if(e.key.code==sf::Keyboard::Escape)w.close();
 if(e.key.code==sf::Keyboard::Space)paused=!paused;
 if(e.key.code==sf::Keyboard::Up)speed=std::min(8.0,speed*2);
 if(e.key.code==sf::Keyboard::Down)speed=std::max(.25,speed/2);
 if(e.key.code==sf::Keyboard::Add||e.key.code==sf::Keyboard::Equal)range=std::min(200.0,range+20);
 if(e.key.code==sf::Keyboard::Subtract||e.key.code==sf::Keyboard::Hyphen)range=std::max(40.0,range-20);
 }}
 double dt=std::min(.05,double(clock.restart().asSeconds()))*speed*(paused?0:1);
 angle=fmod(angle+dt*1.2,6.283185307); elapsed+=dt;
 for(auto &a:aircraft){a.p+=a.v*dt;if(a.p.norm()>90&&a.p.dot(a.v)>0){Eigen::Vector2d n=a.p.normalized();a.v-=2*a.v.dot(n)*n;}a.track.predict(dt);}
 if(elapsed>=.5){elapsed=0;for(auto &a:aircraft){a.track.observe(a.p+Eigen::Vector2d(noise(rng),noise(rng)));a.history.push_back(a.track.x.head<2>());if(a.history.size()>30)a.history.pop_front();}}
 w.clear(sf::Color(8,18,25));
 w.setView(sf::View(sf::FloatRect(0,0,1000,800)));
 sf::Vector2f center(360,410); float radius=310;
 auto project=[&](Eigen::Vector2d p){return center+sf::Vector2f(float(p.x()/range*radius),float(-p.y()/range*radius));};
 auto line=[&](sf::Vector2f a,sf::Vector2f b,sf::Color c){sf::Vertex v[]={sf::Vertex(a,c),sf::Vertex(b,c)};w.draw(v,2,sf::Lines);};
 auto label=[&](std::string s,float x,float y,unsigned size,sf::Color c){if(hasFont){sf::Text t(s,font,size);t.setPosition(x,y);t.setFillColor(c);w.draw(t);}};
 sf::Color green(89,231,174), muted(39,79,80);
 label("AEROTRACK / CIVILIAN RADAR",30,20,25,green);
 label("SYNTHETIC AIRSPACE  |  TRACKING SIMULATION",30,55,13,sf::Color(145,174,183));
 for(int i=1;i<=4;i++){float r=radius*i/4;sf::CircleShape ring(r,100);ring.setOrigin(r,r);ring.setPosition(center);ring.setFillColor(sf::Color::Transparent);ring.setOutlineColor(muted);ring.setOutlineThickness(1);w.draw(ring);}
 line(center-sf::Vector2f(radius,0),center+sf::Vector2f(radius,0),muted);line(center-sf::Vector2f(0,radius),center+sf::Vector2f(0,radius),muted);
 for(int i=0;i<40;i++){double b=angle-i*.018;line(center,center+sf::Vector2f(radius*cos(b),-radius*sin(b)),sf::Color(40,180,115,40-i));}
 label("ACTIVE TRACKS",710,100,18,green);
 int i=0;for(auto &a:aircraft){++i;Eigen::Vector2d p=a.track.x.head<2>();if(p.norm()>range)continue;auto q=project(p);
 for(size_t j=1;j<a.history.size();j++)if(a.history[j-1].norm()<=range&&a.history[j].norm()<=range)line(project(a.history[j-1]),project(a.history[j]),muted);
 Eigen::Vector2d future=p+a.track.x.tail<2>()*4;if(future.norm()<=range)line(q,project(future),green);
 sf::CircleShape dot(4);dot.setOrigin(4,4);dot.setPosition(q);dot.setFillColor(green);w.draw(dot);
 std::string id="AT"+std::to_string(100+i);label(id,q.x+8,q.y-18,12,green);
 label(id+"  "+std::to_string(int(a.altitude))+" ft",710,130+i*39,15,green);
 label("SPD "+std::to_string(int(a.track.x.tail<2>().norm()*3600/1.852))+" kt (sim)",710,148+i*39,11,sf::Color(145,174,183));
 }
 label("SPACE pause   UP/DOWN speed   +/- range",30,755,15,green);
 label("Range "+std::to_string(int(range))+" km  |  "+std::to_string(speed)+"x"+(paused?" PAUSED":""),710,650,14,green);
 w.display();
 }
}
