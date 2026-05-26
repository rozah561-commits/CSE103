#include <stdio.h>
#include <conio.h>//kbhit use kora lagbe tai eta neoya,otherwise use kortam na.
#include <windows.h>//declarations for all of the functions in the Windows API,all the common macros used by Windows programmers, and all the data types used by the various functions.
#define H 30
#define W 60
#define SPACE 750
struct coord {   //(3ta)GLOBAL STRUCTURE[JAR SHUBIDA HOLO SHOB FUNCTION E KAJ KORA JAI]
   int x,y;};

struct Pacman {
   struct coord position;
   int vx,vy;
   int food;};

struct Space {
   struct coord position;
   int vx,vy;
   };


struct Space allspace[SPACE];  //STRUCTURE VARIABLE (array) use kore,space er size upore define kora ache.

struct Pacman myPacMan = {     //STRUCTURE VARIABLE
                           {
                              .x = 1, //1 dile pacman ta 1st line e thakbe,jodi 2 dai tobe 2nd line e thakbe
                              .y = 1
                           },
                              .vx = 0,//[eaidike jodi 0 na diye 1 ba 2 ba 0 theke beshi dile pacman last line e dor dibe,1 jodi dai last er diker 1st line e jabe
                              .vy = 0,//2 dile last er diker 2nd number line e chole jabe.]
                              .food = 0 //0 dilam bcz 1 ta khabaro khaini,jodi 1 ditam tobe 1 ta khabar kheye score 1 hoye jeto
                         };


char field[H][W] =// H=HIGHT,W=WIDTH,size define kora ache upore,array er maddhome ekta field banano holo
{
   { "^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "<                                                          >" },
   { "vvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvv" }
};

void initialize()//total 5 ta function use kora hoyeche eta 1 no
{

   for (int i = 0; i < H; i++) //[space gulate dash print korar jonno row and colum borabor.ja cholbe H,W porjonto
   {
      for (int j = 0; j < W; j++)
      {
         if (field[i][j]==' ')//space gulo te dash boshabe
            field[i][j] = '-';
      }
   }                             //space gulate dash print korar jonno row and colum borabor.ja cholbe H,W porjonto]

   for (int i = 0; i < SPACE; i++) //[randomly space print korar jonno
   {
      allspace[i].vx = 0;
      allspace[i].vy = 0;


      int x,y;
      do
      {
         x = 1 + rand() % (W-1);
         y = 1 + rand() % (H-1);

      } while (field[y][x] != '-');//jodi dash na hoi shaidike space boshbe
      allspace[i].position.x = x;
      allspace[i].position.y = y;
      field[y][x] = ' ';

   }                                //randomly space print korar jonno]


}

void user_input()//2 no function
{
   if (_kbhit())//kbhit() is a function used to check whether a key is pressed or not.
   {
      char c1 = _getch();//eaidike getch holo char input function.mane user je char press korbe keyboard theke ta dekha jabe na just input hoye jabe

      if (c1 == -32)
      {
         char c2 = _getch();

         myPacMan.vx = 0;
         myPacMan.vy = 0;

         switch (c2)//arrow key er jonno eai case gulo use kora,jeno game ta arrow key press kore move korate pari
         {
            case 72: myPacMan.vy = -1; break; // cursor up
            case 80: myPacMan.vy = +1; break; // cursor down
            case 75: myPacMan.vx = -1; break; // cursor left
            case 77: myPacMan.vx = +1; break; // cursor right
         }
      }

   }
}

void move_figures()//3 no function
{

   field[myPacMan.position.y][myPacMan.position.x] = ' ';


     int nx = myPacMan.vx + myPacMan.position.x;
     int ny = myPacMan.vy + myPacMan.position.y;


   if (field[ny][nx] == '^')
   {

      myPacMan.vx = 0;
      myPacMan.vy = 0;
   }
   if (field[ny][nx] == '<')
   {

      myPacMan.vx = 0;
      myPacMan.vy = 0;
   }
   if (field[ny][nx] == '>')
   {

      myPacMan.vx = 0;
      myPacMan.vy = 0;
   }
   if (field[ny][nx] == 'v')
   {

      myPacMan.vx = 0;
      myPacMan.vy = 0;
   }

   myPacMan.position.x += myPacMan.vx;
   myPacMan.position.y += myPacMan.vy;

   if (field[ny][nx] == '-')//dash gulo khabe ekta kore food increase hobe.
   {
      myPacMan.food++;
   }

   field[myPacMan.position.y][myPacMan.position.x] = 'C';//pacman dekte jemon hobe

}


void show_playfield()//4 no function
{
   for (int i = 0; i < H; i++)
   {
      for (int j = 0; j < W; j++)
      {
         printf("%c", field[i][j]);
      }
      printf("\n");
   }

   printf("Score: %d\n", myPacMan.food);
}

void set_cursor_position(int x, int y)//5 no function,etar jonno windows.h use kora holo and sleep er jonno
{

   COORD coord = { x, y };

   SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}



int main(){
     int n;
    Beep(500,500);//eai beep sound gulo game er realistic bhab er jonno deoya.
    Beep(400,500);
    Beep(1000,500);
    Beep(50,500);
    Beep(5000,500);
    printf("\n\n\t\t\t|| ######      ###        #########  ##     ##       ###       ##      # ||\n");
        printf("\t\t\t|| #    #     #   #       #          # #   # #      #   #      # #     # ||\n");
        printf("\t\t\t|| #    #    #     #      #          #  # #  #     #     #     #  #    # ||\n");
  printf("\t\t    ---:|| ######   #########     #          #   #   #    #########    #   #   # || :---\n");
        printf("\t\t\t|| #       #         #    #          #       #   #         #   #    #  # ||\n");
        printf("\t\t\t|| #      #           #   #          #       #  #           #  #     # # ||\n");
        printf("\t\t\t|| #     #             #  #########  #       # #             # #      ## ||\n");


    printf("\n\n\n\n\t\t\t\t\t\t\tINSTRUCTION\n\n");
    printf("\t\t****************************************************************************************\n\n");
    printf("\t\t        'While moving on the predefined path is eaten or erased by the Pacman.\n");
    printf("\t\t\t\t More you eat the path more your score is increased.\n");
    printf("\t\t\t You have to control the behavior and moving direction of the Pacman.'\n");
    printf("\n\t\t\t\t      # ENTER ANY BUTTON TO ENTER INTO THE GAME #\n\n");
    printf("\t\t****************************************************************************************\n\n");
    printf("\t\t\t\t\t\t      ++++++++++++++\n");
   printf("\t\t\t\t\t\t       PRESS 1-EASY");
   printf("\t\t\t\t\t\t\t\t\t\t\t\t      ++++++++++++++");
    printf("\n\n\t\t\t\t\t\t    ++++++++++++++++++");
   printf("\n\t\t\t\t\t\t     PRESS 2-MODERATE");
    printf("\n\t\t\t\t\t\t    ++++++++++++++++++");
    printf("\n\n\t\t\t\t\t\t      ++++++++++++++\n");
   printf("\t\t\t\t\t\t       PRESS 3-HARD\n");
    printf("\t\t\t\t\t\t      ++++++++++++++\n");

   scanf("%d",&n);
    Beep(500,500);
    Beep(400,500);
    Beep(1000,500);
    Beep(50,500);
    Beep(5000,500);


   system("cls");//This library function is used to run system/ command prompt commands and here cls is a command to clear the output screen.


 initialize();//eai function ke loop er baire call kora holo bcz eta loop er moddhe dile khabar gulo erase hobena


   while (1){//shob function ke eaidike call kora holo,loop tar moddhe 1 deoyar mane holo infinite loop,joto porjonto escape korbo na game, toto porjonto game ta continue thakbe.

      user_input();
      move_figures();
      show_playfield();
      Sleep( 1000 / 40 );//eta basically deoya holo pacman er speed ta kemon hobe tar jonno,jodi 1000/950 emon type kichu dai tobe pacman onk dhire dhire jabe.onk slowly khabar gulo khabe,r jodi sleep na dai tobe ektu speed e pacman khabar khai.
      set_cursor_position(0,0);
}
   getch();
}//last of all code er side effect:mouse er left side ekbar click kore game pause kora jai.pause korar jonno kono code use kora hoini tai side effect.



