#pragma once
#include <Eigen/Dense>
struct Tracker {
 Eigen::Vector4d x;
 Eigen::Matrix4d P=Eigen::Matrix4d::Identity()*100;
 explicit Tracker(Eigen::Vector2d p):x(p.x(),p.y(),0,0){}
 void predict(double dt){
  Eigen::Matrix4d F=Eigen::Matrix4d::Identity(); F(0,2)=dt; F(1,3)=dt;
  Eigen::Matrix<double,4,2> G; G<<dt*dt/2,0,0,dt*dt/2,dt,0,0,dt;
  x=F*x; P=F*P*F.transpose()+G*G.transpose()*0.5;
 }
 void observe(Eigen::Vector2d z){
  Eigen::Matrix<double,2,4> H; H<<1,0,0,0,0,1,0,0;
  Eigen::Matrix2d R=Eigen::Matrix2d::Identity()*4;
  Eigen::Matrix<double,4,2> K=P*H.transpose()*(H*P*H.transpose()+R).inverse();
  x+=K*(z-H*x);
  Eigen::Matrix4d A=Eigen::Matrix4d::Identity()-K*H;
  P=A*P*A.transpose()+K*R*K.transpose();
 }
};
