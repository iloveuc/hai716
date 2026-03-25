#include <iostream>
#include <vector>
#include <map>
#include <cassert>
#include "Vec3.h"
typedef std::vector<long int> position;
typedef long unsigned int lui;
#define CLEAN system("clear");

class mapping{
public:
  position current;
  position goal;
  long int n;
  long int m;
  long int borne_gauche=0;
  long int borne_droite=0;
  long int borne_haut=0;
  long int borne_bas=0;
  std::map<long unsigned int,long unsigned int> obstacles;
  long int get_indice(long int i, long int j){
   return i*n+j;
 }
 long int vec_to_pos(position p){
   return p[0]*this->n+p[1];
 }
 position get_pos(long int i, long int j){
   position p;
   p.resize(3);
   p[0]=i;
   p[1]=j;
   p[2]=0;
   return p;
 }
 void object_info(){
   std::cout<<"0== "<<std::endl;
   std::cout<<"1== "<<std::endl;
   std::cout<<"2==O"<<std::endl;
   std::cout<<"3==R"<<std::endl;
   std::cout<<"4==D"<<std::endl;
   std::cout<<"else==U"<<std::endl;
 }
 std::string object_type(int i){
   if(i==0) return " ";
   if(i==1) return " ";
   if(i==2) return "O";
   if(i==3) return "R";
   if(i==4) return "D";
   else return "U";
 }
 void display(){
   for(long int i=0;i<this->n;i++){
     for(long int j=0;j<this->m;j++){
       std::cout<<"|";
       std::cout<<this->object_type(this->obstacles[this->get_indice(i,j)]);
     }
     std::cout<<"|"<<std::endl;
   }
 }
 mapping(){
   position p;
   p.resize(3);p[0]=1;p[1]=1;p[2]=0;
   long int coeff=10;
   std::cout<<"Map n*m please"<<std::endl;
   std::cin>>this->n;
   std::cin>>this->m;
   position dp;
   dp.resize(3);dp[0]=n-1;dp[1]=m-1;dp[2]=0;
   this->current=p;
   this->goal=dp;
   this->borne_gauche=0;
   this->borne_droite=this->n;
   this->borne_haut=this->m;
   this->borne_bas=0;
   int alea=1;
   long int compteur=0;
   std::cout<<"Generation aleatoire? 1 oui, 0 non"<<std::endl;
   std::cin>>alea;
   if(alea==1){
     for(long int i=0;i<this->n;i++){
       for(long int j=0;j<this->m;j++){
         long int objs=(long int)(rand()%2+1);
         if(objs == 2) {compteur++;}
             //std::cout<<compteur<<" ? "<<coeff<<std::endl;
         if(compteur>=coeff) {
           this->obstacles[this->get_indice(i,j)]=2;
           compteur=0;
         }
         else{
           this->obstacles[this->get_indice(i,j)]=objs;
         }
       }
     }
   }
   else{
     long int nb_case=0;
     for(long int i=0;i<this->n;i++){
       for(long int j=0;j<this->m;j++){
         std::cout<<"case "<<nb_case<<std::endl;
         long int obj;
         this->object_info();
         std::cout<<"? : "<<std::endl;
         std::cin>>obj;
         this->obstacles[this->get_indice(i,j)]=obj;
         nb_case++;
       }
     }
   }
       //std::cout<<"robot en "<<this->vec_to_pos(this->current)<<std::endl;
       //std::cout<<"distributeur en "<<this->vec_to_pos(this->goal)<<std::endl;
   this->obstacles[this->vec_to_pos(this->current)]=3;
   this->obstacles[this->vec_to_pos(this->goal)]=4;
   this->display();
   std::cout<<"modif? 1 oui, 0 non"<<std::endl;
   std::cin>>alea;
   while(alea==1){
    std::cout<<"where ? (i,j)"<<std::endl;
    long int obj;
    long int i,j;
    std::cin>>i>>j;
    std::cout<<"for ? "<<std::endl;
    std::cin>>obj;
    this->obstacles[this->get_indice(i,j)]=obj;
    this->display();
    std::cout<<"continue modif? 1 oui, 0 non"<<std::endl;
    std::cin>>alea;
  }
};
mapping(position p,position dp,long int coeff){
 this->current=p;
 this->goal=dp;
 std::cout<<"Map n*m please"<<std::endl;
 std::cin>>this->n;
 std::cin>>this->m;
 assert(p[0]<=this->n-1 && p[1]<=this->m-1);
 assert(dp[0]<=this->n-1 && dp[1]<=this->m-1);
 this->borne_gauche=0;
 this->borne_droite=this->n;
 this->borne_haut=this->m;
 this->borne_bas=0;
 int alea=1;
 long int compteur=0;
 std::cout<<"Generation aleatoire? 1 oui, 0 non"<<std::endl;
 std::cin>>alea;
 if(alea==1){
   for(long int i=0;i<this->n;i++){
     for(long int j=0;j<this->m;j++){
       long int objs=(long int)(rand()%2+1);
       if(objs == 2) {compteur++;}
             //std::cout<<compteur<<" ? "<<coeff<<std::endl;
       if(compteur>=coeff) {
         this->obstacles[this->get_indice(i,j)]=2;
         compteur=0;
       }
       else{
         this->obstacles[this->get_indice(i,j)]=objs;
       }
     }
   }
 }
 else{
   long int nb_case=0;
   for(long int i=0;i<this->n;i++){
     for(long int j=0;j<this->m;j++){
       std::cout<<"case "<<nb_case<<std::endl;
       long int obj;
       this->object_info();
       std::cout<<"? : "<<std::endl;
       std::cin>>obj;
       this->obstacles[this->get_indice(i,j)]=obj;
       nb_case++;
     }
   }
 }
       //std::cout<<"robot en "<<this->vec_to_pos(this->current)<<std::endl;
       //std::cout<<"distributeur en "<<this->vec_to_pos(this->goal)<<std::endl;
 this->obstacles[this->vec_to_pos(this->current)]=3;
 this->obstacles[this->vec_to_pos(this->goal)]=4;
 this->display();
 std::cout<<"modif? 1 oui, 0 non"<<std::endl;
 std::cin>>alea;
 while(alea==1){
  std::cout<<"where ? (i,j)"<<std::endl;
  long int obj;
  long int i,j;
  std::cin>>i>>j;
  std::cout<<"for ? "<<std::endl;
  std::cin>>obj;
  this->obstacles[this->get_indice(i,j)]=obj;
  this->display();
  std::cout<<"continue modif? 1 oui, 0 non"<<std::endl;
  std::cin>>alea;
}
};
std::vector<long int> get_borne(){
 std::vector<long int> p;
 p.resize(4);
 p[0]=this->borne_gauche;
 p[1]=this->borne_droite;
 p[2]=this->borne_haut;
 p[3]=this->borne_bas;
 return p;
}
position where(){
 return this->current;
}
std::vector<std::vector<long int>> getSuivant(std::vector<long int> pos){
  position borne=this->get_borne();
          position stop=this->goal;// y
          std::vector<std::vector<long int>> resultat;
          long int gp=(pos[0]+1>borne[1]? pos[0]+1 : -1); // x -> 
          long int dp=(pos[0]-1<borne[0]? pos[1]-1 : -1); // <- x
          long int hp=(pos[1]+1<borne[2]? pos[0]+1 : -1); /*     ^
                                                                 |
                                                                 x */
          
          long int bp=(pos[1]-1>borne[3]? pos[1]-1 : -1); /*   x
                                                               |
                                                               v */
          if(gp!=-1 &&   (
            this->obstacles[vec_to_pos(pos)]==0||
            this->obstacles[vec_to_pos(pos)==1]||
            this->obstacles[vec_to_pos(pos)==4])){
            std::vector<long int> dpl;
          dpl.resize(pos.size());
          dpl=pos;
          dpl[0]=gp;
          resultat.push_back(dpl);
        }
        if(dp!=-1 &&   (
          this->obstacles[vec_to_pos(pos)]==0||
          this->obstacles[vec_to_pos(pos)==1]||
          this->obstacles[vec_to_pos(pos)==4])){ 
          std::vector<long int> dpl;
        dpl.resize(pos.size());
        dpl=pos;
        dpl[0]=dp;
        resultat.push_back(dpl);
      }
      if(hp!=-1 &&   (
        this->obstacles[vec_to_pos(pos)]==0||
        this->obstacles[vec_to_pos(pos)==1]||
        this->obstacles[vec_to_pos(pos)==4])){
        std::vector<long int> dpl;
      dpl.resize(pos.size());
      dpl=pos;
      dpl[0]=gp;
      resultat.push_back(dpl);
    }
    if(bp!=-1 &&   (
      this->obstacles[vec_to_pos(pos)]==0||
      this->obstacles[vec_to_pos(pos)==1]||
      this->obstacles[vec_to_pos(pos)==4])){
      std::vector<long int> dpl;
    dpl.resize(pos.size());
    dpl=pos;
    dpl[0]=gp;
    resultat.push_back(dpl);
  }
  return resultat;
}
void set_robbot_pos(position p){
  this->current=p;
} 
/*void operator = (mapping &mp){
  this->current=mp.current;
  this->goal=mp.goal;
  this->n=mp.n;
  this->m=mp.m;
  this->borne_gauche=mp.borne_gauche;
  this->borne_droite=mp.borne_droite;
  this->borne_haut=mp.borne_haut;
  this->borne_bas=mp.borne_bas;
  this->current_pos_x=mp.current_pos_x;
  this->current_pos_y=mp.current_pos_y;
  this->borne_avant=mp.borne_avant;
  this->borne_arriere=mp.borne_arriere;
  this->obstacles=mp.obstacles;
}*/
};
