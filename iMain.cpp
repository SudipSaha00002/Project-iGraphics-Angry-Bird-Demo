#include "iGraphics.h"
#include<iostream>
#include<stdio.h>
#include<string.h>
#include<math.h>
#include<string>
#include <windows.h>
#include<Mmsystem.h>


using namespace std;
#define g 9.8/100
#define G 9.8
#define PI 3.1416

int xCircle;
int yCircle;
int radius=80;
double q=0;
int xBall=xCircle;
int yBall=yCircle;
int radiusBall=5;
int xAxis;
int yAxis;
int v=12;
int vx=v*cos(q*PI/180);
int vy=v*sin(q*PI/180);
int p;
int mposx,mposy;
int check=0;
int curveCenterX=250+100;
int curveCenterY=100;
int diameter;
int xline =xCircle+(radius+30)*cos(q*PI/180);
int yline =yCircle+(radius+30)*sin(q*PI/180);
int screenRadius=250;
int timeChange=1;
int timeMax;
int rMax;
int xBox=500,yBox=0;
char bc[1][20]={"wall.bmp"};
int bcindex=0;
int birdVelocityX = 0;
int birdVelocityY = 0;
int prevMouseX = 0;
int prevMouseY = 0;
int xB=800,yB=0,dxB=70,dyB=70;
int score=0;
bool show_ded=false;
bool high_score=false;
//bool show_score=false;
bool play=false;
char str_score[10]="0";
char str_scor[10]="0";
typedef struct dotline{
    int x;
    int y;
};
dotline line[100];
//void change();
int red=255,green=255,blue=255;

char a[3][20]={"heart1.bmp","heart3.bmp","heart3.bmp"};
int heart=3;
char b[1][20]={"retry.bmp"};
int bindex=0;
bool reminder=false;
bool decreased=false;
bool collided=false;
int i=0;
char menu[1][20]={"menu.bmp"};
int menuindex=0;

bool menu1=true;

void store_score(){
    //if(store_score){
    FILE *ftptr=fopen("highScore.txt","a");
    fprintf(ftptr,"%d\n",score);
    fclose(ftptr);
    //show_score=false;
    //}
}
void iDraw(){
    iClear();
    if(menu1==true){
    //PlaySound("menu_music.wav",NULL,SND_LOOP|SND_ASYNC);
    iShowBMP(0,0,menu[menuindex]);
    }else if(play){
    PlaySound(0,0,0);
    if(heart>0){
    iShowBMP(0,0,bc[bcindex]);
    for(int i=0;i<heart;i++){
    iShowBMP2(50+i*70,500,a[i],0);
    }

    iSetColor(255,0,0);
    iLine(0,yAxis,1000,yAxis);
    iLine(xAxis,0,xAxis,500);
   // iSetColor(255,255,255);
    //iCircle(xCircle,yCircle,radius,1000);
    iSetColor(255,155,0);
    iLine(xCircle,yCircle,xline,yline);
    iSetColor(255,0,0);
    iFilledCircle(xBall,yBall,radiusBall*2,1000);

     if(((xBall+radiusBall>=xB && xBall+radiusBall<=xB+10) && (yBall<=yB+dyB && yBall>=yB))){

       collided=true;
   }else if(((yBall+radiusBall>=yB && yBall+radiusBall<=yB+10) || (yBall-radiusBall >= yB +dyB && yBall -radiusBall<= yB +dyB+10)) && xBall>=xB && xBall<=xB+dxB){
        collided=true;
    }
    int tempx,tempy;
    if(collided){
            PlaySound("pig_dead.wav",NULL,SND_LOOP|SND_ASYNC);
        show_ded=true;
        tempx=xB;
        tempy=yB;
        score++;
        //show_score=true;
        int store=score;
        int store2=score;
        int dig_count=0;
        while(store){
            store/=10;
            dig_count++;
        }
        while(store2){
        int temp=store2%10;
        str_score[dig_count-1]=temp+'0';
        store2/=10;
        dig_count--;
        }
        iSetColor(255,0,0);
        reminder=true;
        collided=false;
        xB=rand()%930;
        if(xB<=200){
            xB+=200;
        }
        yB=rand()%450;
        if(yB<=200){
            yB+=200;
        }

    }else{
        iSetColor(255,110,170);
    }
//if(show_ded){
//    iShowBMP2(tempx,tempy,"pig_ded.bmp",255);
//}
    iShowBMP2(xB,yB,"pig_happy.bmp",255);
    iSetColor(255,255,0);
    iText(850,520,str_score,GLUT_BITMAP_TIMES_ROMAN_24);
    iSetColor(255,255,0);
    iText(750,520,"SCORE :",GLUT_BITMAP_TIMES_ROMAN_24);

    if(xBall+radiusBall>=xB+dxB && xBall+radiusBall<=xB +dxB +15 && reminder==false && decreased==false){
        heart--;
        decreased=true;
    }
}
    else if(heart<=0){
        if(i==0){
        store_score();
        }
        i++;
        iShowBMP(0,0,b[bindex]);
        FILE *ftptr=fopen("highScore.txt","a");
            fprintf(ftptr,"%d\n",score);
            fclose(ftptr);
        int store=score;
        int store2=score;
        int dig_count=0;
        while(store){
            store/=10;
            dig_count++;
        }
        while(store2){
        int temp=store2%10;
        str_score[dig_count-1]=temp+'0';
        store2/=10;
        dig_count--;
        }
        iSetColor(255,155,0);
        iText(370,320,"YOUR SCORE :",GLUT_BITMAP_TIMES_ROMAN_24);
        iSetColor(255,155,0);
        iText(550,320,str_score,GLUT_BITMAP_TIMES_ROMAN_24);
        FILE *f_high_score=fopen("highScore.txt","r");
            int score=0,maximum=0;
            while(fscanf(f_high_score,"%d\n",&score)!=EOF){
                    if(score>maximum){
                        maximum=score;
                    }
            }
            fclose(f_high_score);
        int stor=maximum;
        int sto=maximum;
        int dig=0;
        while(stor){
            stor/=10;
            dig++;
        }
        while(sto){
        int temp=sto%10;
        str_scor[dig-1]=temp+'0';
        sto/=10;
        dig--;
        }
        iSetColor(255,155,0);
        iText(370,420,"HIGH SCORE :",GLUT_BITMAP_TIMES_ROMAN_24);
        iText(550,420,str_scor,GLUT_BITMAP_TIMES_ROMAN_24);
        iSetColor(255,155,255);
        iText(370,70,"PRESS 'M' FOR MENU",GLUT_BITMAP_TIMES_ROMAN_24);
    }

    }else if(high_score){
        FILE *f_high_score=fopen("highScore.txt","r");
            int score=0,maximum=0;
            while(fscanf(f_high_score,"%d\n",&score)!=EOF){
                    if(score>maximum){
                        maximum=score;
                    }
            }
            fclose(f_high_score);
        int stor=maximum;
        int sto=maximum;
        int dig=0;
        while(stor){
            stor/=10;
            dig++;
        }
        while(sto){
        int temp=sto%10;
        str_scor[dig-1]=temp+'0';
        sto/=10;
        dig--;
        }
        iShowBMP(0,0,"high_score.bmp");
        iSetColor(155,0,0);
        iText(370,320,"HIGH SCORE :",GLUT_BITMAP_TIMES_ROMAN_24);
        iSetColor(155,0,0);
        iText(550,320,str_scor,GLUT_BITMAP_TIMES_ROMAN_24);
    }
}



/*
	function iDraw() is called again and again by the system.
*/



	//function iMouseMove() is called when the user presses and drags the mouse.
	//(mx, my) is the position where the mouse pointer is.

void iMouseMove(int mx, int my)
{
  // Calculate the velocity of the bird based on the change in mouse position

  // Update the previous mouse position

}


	//function iMouse() is called when the user presses/releases the mouse.
	//(mx, my) is the position where the mouse pointer is.

void iMouse(int button, int state, int mx, int my)
{
    //if(button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
   // {
    double a=mx-50;
     double b=my-50;
     q=atan2(b,a)*180/PI;
     xline=xCircle+(radius+30)*cos(q*PI/180);
     yline=yCircle+(radius+30)*sin(q*PI/180);
     vx=v*cos(q*PI/180);
     vy=v*sin(q*PI/180);
     diameter=curveCenterX+(screenRadius)*cos(q*PI/180);
     diameter=diameter/2;
     if(button==GLUT_LEFT_BUTTON && state==GLUT_DOWN){

     }
     if(button==GLUT_RIGHT_BUTTON && state==GLUT_DOWN){

     }


     if(mx>=435 && mx<=562 && my>=258 && my<=303){
        play=true;
        menu1=false;
     }
    if(mx>=410 && mx<=588 && my>=155 && my<=195){
            high_score=true;
            menu1=false;
    }
    if(mx>=858 && mx<=950 && my>=29 && my<=68){
        exit(0);
    }
    if(high_score==true){
        if(mx>=862 && mx<=950 && my>=518 && my<=558){
        menu1=true;
    }
    }

   }
        //place your codes here
        //printf("x = %d, y= %d\n",mx,my);
        //x += 5;
        //y += 5;


    void iPassiveMouseMove(int mx,int my){
    mposx=mx;
    mposy=my;
    if(mx==2){}
    else if(my==2){}
   // if(button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN)
    //{
        //place your codes here
       // x -= 5;
        //y -= 5;
    //}
}

/*
	function iKeyboard() is called whenever the user hits a key in keyboard.
	key- holds the ASCII value of the key pressed.
*/
void iKeyboard(unsigned char key)
{
    if(key == ' ')
    {
        check=1;
        cout <<"DONT HIT ME"<<check<<endl;
    }
    if(key =='r'){
        heart=3;
        xB=800,yB=0;
        score=0;
        str_score[0]='0';
        str_score[1]='\0';
    }
    if(key =='p'){
            menu1=false;

    }
    if(key=='m'){
        menu1=true;
        PlaySound("menu_music2.wav",NULL,SND_ASYNC);
        play=false;

    }
    //place your codes for other keys here
}

/*
	function iSpecialKeyboard() is called whenver user hits special keys like-
	function keys, home, end, pg up, pg down, arraows etc. you have to use
	appropriate constants to detect them. A list is:
	GLUT_KEY_F1, GLUT_KEY_F2, GLUT_KEY_F3, GLUT_KEY_F4, GLUT_KEY_F5, GLUT_KEY_F6,
	GLUT_KEY_F7, GLUT_KEY_F8, GLUT_KEY_F9, GLUT_KEY_F10, GLUT_KEY_F11, GLUT_KEY_F12,
	GLUT_KEY_LEFT, GLUT_KEY_UP, GLUT_KEY_RIGHT, GLUT_KEY_DOWN, GLUT_KEY_PAGE UP,
	GLUT_KEY_PAGE DOWN, GLUT_KEY_HOME, GLUT_KEY_END, GLUT_KEY_INSERT
*/
void iSpecialKeyboard(unsigned char key)
{

    if(key == GLUT_KEY_END)
    {
        exit(0);
    }
    if(key==GLUT_KEY_UP){
        if(q<=80 && check==0){
            q+=5;
            xline=xCircle+(radius+30)*cos(q*PI/180);
            yline=yCircle+(radius+30)*sin(q*PI/180);
            vx=v*cos(q*PI/180);
            vy=v*sin(q*PI/180);
            timeMax=v*sin(q*PI/180)/g;
            rMax=v*v*sin(2*q*PI/180)/g;
        }
    }
    if(key==GLUT_KEY_DOWN){
        if(q>=0 && check==0){
            q-=5;
            xline=xCircle+(radius+30)*cos(q*PI/180);
            yline=yCircle+(radius+30)*sin(q*PI/180);
            vx=v*cos(q*PI/180);
            vy=v*sin(q*PI/180);
            timeMax=v*sin(q*PI/180)/g;
            rMax=v*v*sin(2*q*PI/180)/g;
        }
    }
    if(key==GLUT_KEY_LEFT){
        if(q<=80 && check==0){
            q+=5;
            xline=xCircle+(radius+30)*cos(q*PI/180);
            yline=yCircle+(radius+30)*sin(q*PI/180);
            vx=v*cos(q*PI/180);
            vy=v*sin(q*PI/180);
            timeMax=v*sin(q*PI/180)/g;
            rMax=v*v*sin(2*q*PI/180)/g;
        }
    }
    if(key==GLUT_KEY_RIGHT){
        if(q<=80 && check==0){
            q-=5;
            xline=xCircle+(radius+30)*cos(q*PI/180);
            yline=yCircle+(radius+30)*sin(q*PI/180);
            vx=v*cos(q*PI/180);
            vy=v*sin(q*PI/180);
            timeMax=v*sin(q*PI/180)/g;
            rMax=v*v*sin(2*q*PI/180)/g;
        }
    }

    //place your codes for other keys here
}
   //place your codes for other keys here
void change(){

    if (check==1){
        xBall=v*cos(q*PI/180)*timeChange;
        yBall=xBall*tan(q*PI/180)-0.5*g*pow(xBall,2)/pow((v*cos(q*PI/180)),2);
        if(timeChange!=timeMax)
            timeChange++;
        if(yBall<0){
            timeChange=1;
            timeMax=0;
            check=0;
            collided=false;
            xBall=yBall=0;
            reminder=false;
            decreased=false;
            show_ded=false;

        }
    }
}

int main()
{
    //place your own initialization codes here.
    p=iSetTimer(1,change);
    if(menu1==true){
        PlaySound("menu_music2.wav",NULL,SND_LOOP|SND_ASYNC);
    }
    if(collided){
        PlaySound("pig_dead.wav",NULL,SND_LOOP|SND_ASYNC);
    }
    iInitialize(1000, 600, "Angry Bird");
    return 0;
}
