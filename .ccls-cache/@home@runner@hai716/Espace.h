#include<iostream>
#include<ctime>
#include<chrono>
#include<time.h>
#include<algorithm>
#include<cmath>
#include<vector>
#include<string>
#include<x86intrin.h>

class Espace{
    private :
        float x;
        float y;
        float z=0;
        float type_dedans;
    public :
        float get_x(){return this->x;}
        float get_y(){return this->x;}
        float get_z(){return this->x;}
        float get_object(){return this->type_dedans;}

        Espace(float a, float b,float c,float d){
            this->x=a;
            this->y=b;
            this->z=c;
            this->type_dedans=d;
        };

        /*
        Espace(Espace e){
            this->x=e->get_x();
            this->y=e->get_y();
            this->z=e->get_z();
            this->type_dedans=e->get_object();
        };
        */

        std::string traduction(){
            if(this->get_object()==0) return "rien";
            else if(this->get_object()==1) return "obstacle";
            else if(this->get_object()==2) return "distributeur";
            else if(this->get_object()==3) return "personne";
            else return "robot";
        };

				bool mouvement(int x,int y, int z){
					if(x<0 || y<0 || z<0){
						return false;
					}
					else if(x>x_max || y>y_max || z>z_max){
						return false;
					}
					else{
						return true;
					}
				}
};
