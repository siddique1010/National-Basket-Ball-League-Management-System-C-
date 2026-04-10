#ifndef PLAYER_H
#define PLAYER_H

#include<iostream>
#include<string>
#include<fstream>
using namespace std;

class Player{
    private:
    string name;
    string username;
    string password;
    int age;
    int pointScored;

    public:

    Player();

    Player(string n,string u,string p,int a);

    Player(const Player &p);

    ~Player();

    Player& operator=(const Player &p);

    string getName()const;
    string getUsername()const;
    int getPoints()const;

    //action
    bool SignIn();
    void SignUp();

    void AddPoints(int pts);


    void SaveToFile();
    void  LoadFromFile();
    

};

#endif


#include "Player.h"


Player::Player(){
   // cout<<"[Player] Default constructor called"<<endl;
    name="";
    username="";
    password="";
    age=0;
    pointScored=0;
}

Player::Player(string n,string u,string p,int a){
   // cout<<"[Player] parametrized constructor called"<<endl;
    name=n;
    username=u;
    password=p;
    age=a;
    pointScored=0;

}

Player::Player(const Player &p){
   // cout<<"[Player] copy constructor called "<<endl;
    name = p.name;
    username=p.username;
    password=p.password;
    age= p.age;
    pointScored=p.pointScored;
}

Player::~Player(){
  //  cout<<"[Player] Destructor called for "<<name<<endl;
}


Player& Player::operator=(const Player &p){
   // cout<<"[Player] Assignment operator called  "<<endl;
   if(this==&p){
    return *this;
   }

   name = p.name;
   username=p.username;
   password=p.password;
   age=p.age;
   pointScored=p.pointScored;

   return *this;

}

string Player::getName()const{
    return name;

}
string Player::getUsername()const{
    return username;

}
int Player::getPoints()const{
    return pointScored;

}

void Player::AddPoints(int pts){
    pointScored+=pts;
    cout<<"[Player] Added "<<pts<<" points to "<<name<<endl;
}

void Player::SignUp(){
    //cout<<"[Played] SignUp called "<<endl;
    cout<<"Enter Name : ";
    cin>>name;
    cout<<"Enter username : ";
    cin>>username;
    cout<<"Enter Password : ";
    cin>>password;
    cout<<"Enter Age : ";
    cin>>age;
    pointScored=0;

}

bool Player::SignIn(){
    // cout<<"[Played] SifIN called "<<endl;
    string p;
    // cout<<"Enter username : ";
    // cin>>u;
    cout<<"Enter password : ";
    cin>>p;
    return ( p==password);
}

void Player::SaveToFile(){
    ofstream fout(username + "_Player.dat", ios::binary);
    fout.write((char*)this,sizeof(Player));
    fout.close();
    // cout<<"[Player] Data saved to file "<<endl;

}

void Player::LoadFromFile(){
    ifstream fin(username + "_Player.dat",ios::binary);
    if(fin){
        fin.read((char*)this,sizeof(Player));
        cout<<"[Player] Data Loaded from file "<<endl;

    }
    else{
        cout<<"[Player] No data found for "<<username<<endl;
    }
    fin.close();
}

#ifndef COACH_H
#define COACH_H

#include<iostream>
#include<string>
using namespace std;

class Coach{
    private:
     string name;
    string username;
    string password;
    int experience;
    public:
    Coach();
    Coach(string n,string u,string p,int e);

    Coach(const Coach &c);
    ~Coach();

    Coach& operator=(const Coach &c);


    string getName()const;
    string getUsername()const;

    void SignUp();
    bool SignIn();
};
#endif


#include "Coach.h"

Coach::Coach(){
   // cout<<"[Player] Default constructor called"<<endl;
    name="";
    username="";
    password="";
    experience=0;
}

Coach::Coach(string n,string u,string p,int e){
   // cout<<"[Player] parametrized constructor called"<<endl;
    name=n;
    username=u;
    password=p;
    experience=e;

}



Coach::Coach(const Coach &p){
   // cout<<"[Player] copy constructor called "<<endl;
    name = p.name;
    username=p.username;
    password=p.password;

    experience=p.experience;
}

Coach::~Coach(){
  //  cout<<"[Player] Destructor called for "<<name<<endl;
}

Coach& Coach::operator=(const Coach &p){
   // cout<<[Player] Assignment operator called  "<<endl;
   if(this==&p){
    return *this;
   }

   name = p.name;
   username=p.username;
   password=p.password;
     experience=p.experience;
 

   return *this;

}

string Coach::getName()const{
    return name;

}
string Coach::getUsername()const{
    return username;

}

void Coach::SignUp(){
    //cout<<"[Played] SignUp called "<<endl;
    cout<<"Enter Name : ";
    cin>>name;
    cout<<"Enter username : ";
    cin>>username;
    cout<<"Enter Password : ";
    cin>>password;
    cout<<"Enter Experenice : ";
    cin>>experience;
  

}

bool Coach::SignIn(){
    // cout<<"[Played] SifIN called "<<endl;
    string p;
    // cout<<"Enter username : ";
    // cin>>u;
    cout<<"Enter password : ";
    cin>>p;
    return ( p==password);
}




#ifndef TEAM_H
#define TEAM_H


#include<iostream>
#include<string>
#include<fstream>
#include "Player.h"
#include "Coach.h"
using namespace std;

class Team{
    private:
    string teamName;
    Coach coach;
    Player* players; // dynamic memory
    int playerCount;
    static const int macPlayers;

    public:
    Team();
    Team(string name,Coach c);
    Team(const Team& t);
    ~Team();
    Team& operator=(const Team &t);


    string getTeamName()const;
    Coach getCoach()const;
    int getPlayerCount()const;
    Player* getPlayers()const;



    /// action
    void AddPlayer(Player p);
    void DisplayTeam()const;


    // operator overloading

    int operator+()const;    // returns total points of team


    void SaveToFile();
    void LoadFromFile();

    // friend function use to display team
    friend void DisplayTeamFriend(const Team& t);


};
#endif

#include "Team.h"

// initialize static const
const int Team::macPlayers=5;

Team::Team(){
   // cout<<"[Team] Default constructor called"<<endl;

   teamName="";
   playerCount=0;
   players = new Player[macPlayers];

}

Team::Team(string n, Coach c){
   // cout<<"[Team] paramettrized constructor called"<<endl;

   teamName=n;
   coach=c;
   playerCount=0;
   players = new Player[macPlayers];

}

Team::Team(const Team &t){
   // cout<<"[Team] Copy constructor called"<<endl;
     teamName=t.teamName;
   coach=t.coach;
   playerCount = t.playerCount;
    players = new Player[macPlayers];

    for(int i=0;i<playerCount;i++){
        players[i] = t.players[i];
    }
}

Team::~Team(){
                //cout<<"[Team] destructor called for "<<teamName<<endl;
                delete[] players;
}

Team& Team::operator=(const Team& t){
     // cout<<"[Team] assignment operator called"<<endl;
     if(this==&t){
        return *this;
     }
     delete[] players;


    teamName=t.teamName;
   coach=t.coach;
   playerCount = t.playerCount;

    players = new Player[macPlayers];

    for(int i=0;i<playerCount;i++){
        players[i] = t.players[i];
    }
    return *this;

}


string Team::getTeamName()const{
    return teamName;
}
Coach Team::getCoach()const{
    return coach;
}
int Team::getPlayerCount()const{
    return playerCount;
}
Player* Team::getPlayers()const{
    return players;
}

void Team::AddPlayer(Player p){
    if(playerCount<macPlayers){
        players[playerCount] = p;
        playerCount++;
        cout<<"[Team] Player : "<<p.getName()<<" added to : "<<teamName<<endl;
    }
    else
    cout<<"[Team] team is Full "<<endl;
}

// Display team
void Team::DisplayTeam()const{
    cout<<"Team : "<<teamName<<" , Coach : "<<coach.getName()<<" added to "<<teamName<<endl;
    cout<<"Players are : "<<endl;
    for(int i=0;i<playerCount;i++){
        cout<<i+1<<" . "<<players[i].getName()<<" | Points : "<<players[i].getPoints()<<endl;
    }

}

// operator overload + to sum total points

int Team ::operator+()const{
    int total=0;
     for(int i=0;i<playerCount;i++){
        total+=players[i].getPoints();
     }
     return total;
}

// friend function
void DisplayTeamFriend(const Team &t){
    cout<<"[Friend] Team : "<<t.teamName<<", coach : "<<t.coach.getName()<<endl;
     for(int i=0;i<t.playerCount;i++){
        cout<<"Player : "<<t.players[i].getName()<<" | Points "<<t.players[i].getPoints()<<endl;

     }
}

void Team::SaveToFile(){
    ofstream fout(teamName + "_Team.dat", ios::binary);
    fout.write((char*)this,sizeof(Team));
    fout.close();
    // cout<<"[Team] Data saved to file "<<endl;

}

void Team::LoadFromFile(){
    ifstream fin(teamName + "_Team.dat",ios::binary);
    if(fin){
        fin.read((char*)this,sizeof(Team));
        cout<<"[Team] Data Loaded from file "<<endl;

    }
    else{
        cout<<"[Team] No data found for "<<teamName<<endl;
    }
    fin.close();
}

#ifndef LEAGUE_H
#define LEAGUE_H

#include<iostream>
#include<string>
#include "Team.h"
using namespace std;

class League{
    private:
    Team* teams;
    int teamCount;
    static const int maxTeams;
    public:

    League();
    ~League();


    void AddTeam(Team t);
    void DisplayTeam()const;
    void playMatch(int t1Index,int t2Index);
    void ShowBestPlayer()const;
    void ShowLeagueWinner()const;
    void AddPlayerToTeam(int TeamIndex,Player p);


    void SaveLeague();
    void LoadLeague();



};


#endif

#include "League.h"


#include<fstream>
#include<cstdlib>
#include<ctime>


const int League::maxTeams=5;

League::League(){
    // cout<<"[League]constructor called "<<endl;
    teamCount = 0;
    teams = new Team[maxTeams];
    srand(time(0));
}

League::~League(){
    //cout<<"[league] Destructor Called "<<endl;
    delete[] teams;
}


void League::AddTeam(Team t){
    if(teamCount<maxTeams){
        teams[teamCount]  = t;
        teamCount++;
        cout<<"[league] Team Added Successfully ok "<<endl;

    }
    else{
        cout<<"[league]  league is Full "<<endl;

    }
}

void League::DisplayTeam()const{
    cout<<"[league] Available Teams"<<endl;
    for(int i=0;i< teamCount;i++){
        DisplayTeamFriend(teams[i]);  // friend function sa sari team la lo onr bt ine
        cout<<"\n>>>>>>><<<<<<<<"<<endl;
    }
}

void League::AddPlayerToTeam(int teamIndex,Player p){

    if(teamIndex>=0 && teamIndex<maxTeams) 
         teams[teamIndex].AddPlayer(p);
    else
        cout<<"[League] Invalid Team "<<endl;

}

// void League:: playMatch(int t1Index,int t2Index){
//     if(t1Index>=teamCount || t2Index>=teamCount || t1Index==t2Index){
//         cout<<"[League] Invalid Match "<<endl;
//     }
//     int t1Points =+teams[t1Index]; // operator +
//     int t2Points =+teams[t2Index];  // operator +

//     cout<<"[league] MAtch : "<<teams[t1Index].getTeamName()<<" VS "<<teams[t2Index].getTeamName()<<endl;
//     cout<<"Final Points : "<<t1Points<<" - "<<t2Points<<endl;

// }

void League::playMatch(int t1Index,int t2Index){
    if(t1Index>=teamCount || t2Index>=teamCount || t1Index==t2Index){
        cout<<"[League] Invalid Match "<<endl;
        return;
    }

    Player* t1 = teams[t1Index].getPlayers();
    Player* t2 = teams[t2Index].getPlayers();

    int t1Points = 0;
    int t2Points = 0;

    // Add random points
    for(int i=0;i<teams[t1Index].getPlayerCount();i++){
        int pts = rand()%20 + 1;
        t1[i].AddPoints(pts);
        t1Points += pts;
    }

    for(int i=0;i<teams[t2Index].getPlayerCount();i++){
        int pts = rand()%20 + 1;
        t2[i].AddPoints(pts);
        t2Points += pts;
    }

    cout<<"[League] Match: "<<teams[t1Index].getTeamName()
        <<" VS "<<teams[t2Index].getTeamName()<<endl;

    cout<<"Score: "<<t1Points<<" - "<<t2Points<<endl;
}

void League::ShowBestPlayer()const{
    Player best;
    int maxPts =-1;

    for(int i=0;i<teamCount;i++){
        Player* p1 = teams[i].getPlayers();
        for(int j=0;j<teams[i].getPlayerCount();j++){
                if(p1[j].getPoints()>maxPts){
                    maxPts = p1[j].getPoints();
                    best = p1[j];
                }
        }
    }
    cout<<"[league] Best Player : "<<best.getName()<<" | Points : "<<best.getPoints()<<endl;

}

void League::ShowLeagueWinner()const{
    int maxPts=-1;
    int index=-1;
    for(int i=0;i<teamCount;i++){
        int total =+teams[i]; // operator +
        if(maxPts<total){
            maxPts = total;
            index = i;
        }
    }
    if(index!=-1){
        cout<<"[League] Team Winner : "<<teams[index].getTeamName()<<" | Points : "<<maxPts<<endl;

    }
}

void League::SaveLeague(){
    ofstream fout("_League.txt");

    fout << teamCount << endl;

    for(int i=0;i<teamCount;i++){
        fout << teams[i].getTeamName() << endl;
        fout << teams[i].getPlayerCount() << endl;

        Player* p = teams[i].getPlayers();

        for(int j=0;j<teams[i].getPlayerCount();j++){
            fout << p[j].getName() << endl;
            fout << p[j].getPoints() << endl;
        }
    }

    fout.close();
    cout<<"[League] Saved Successfully\n";
}

void League::LoadLeague(){
    ifstream fin("_League.txt");

    if(!fin){
        cout<<"No League Data Found\n";
        return;
    }

    fin >> teamCount;
    fin.ignore();

    delete[] teams;
    teams = new Team[maxTeams];

    for(int i=0;i<teamCount;i++){
        string tname;
        getline(fin, tname);

        int pcount;
        fin >> pcount;
        fin.ignore();

        Team t(tname, Coach());

        for(int j=0;j<pcount;j++){
            string pname;
            int pts;

            getline(fin, pname);
            fin >> pts;
            fin.ignore();

            Player p(pname,"temp","temp",20);
            p.AddPoints(pts);

            t.AddPlayer(p);
        }

        teams[i] = t;
    }

    fin.close();
    cout<<"[League] Loaded Successfully\n";
}

#include<iostream>
#include "Player.h"
#include "Coach.h"
#include "Team.h"
#include "League.h"
using namespace std;
#define RED "\033[31m"
#define GREEN "\033[32m"
#define RESET "\033[0m"

int main(){
    League league;


    static Player* players = new Player[50];
    static int playerCount = 0;
    static Coach* Coaches = new Coach[10];
    static int coachesCount = 0;

    while(true){
        cout<<"\n\n\t\t\t\t"<<GREEN<<">>>>>->"<<RESET<<
        " National BasketBall League (NBL) "
        <<GREEN<<"<-<<<<<"<<RESET<<"\t\t\t\t\n\n";
        cout<<"\t\t\t\t\t1. >Player SignUp<\t\t\t\t\t\n ";
        cout<<"\t\t\t\t\t2. >Player SignIn<\t\t\t\t\t\n ";
        cout<<"\t\t\t\t\t3. >Coach SignUp<\t\t\t\t\t\n ";
        cout<<"\t\t\t\t\t4. >Coach SignIn<\t\t\t\t\t\n ";
        cout<<"\t\t\t\t\t5. >Create Team<\t\t\t\t\t\n ";
        cout<<"\t\t\t\t\t6. >Add Player To Team <\t\t\t\t\t\n ";
        cout<<"\t\t\t\t\t7. >Display Teams<\t\t\t\t\t\n ";
        cout<<"\t\t\t\t\t8. >Play Match<\t\t\t\t\t\n ";
        cout<<"\t\t\t\t\t9. >Show Best Player<\t\t\t\t\t\n ";
        cout<<"\t\t\t\t\t10. >Show League Winner<\t\t\t\t\t\n ";
        cout<<"\t\t\t\t\t11. >Save League<\t\t\t\t\t\n ";
        cout<<"\t\t\t\t\t12. >Load League<\t\t\t\t\t\n ";
        cout<<"\t\t\t\t\t13. >Program End<\t\t\t\t\t\n ";
        int choice;
        cout<<"User Choice : ";
        cin>>choice;

        if(choice==1){
            cout<<"[Main] Player SgnUp Selected "<<endl;
            players[playerCount].SignUp();
            playerCount++;
        }
          else if(choice==2){
            cout<<"[Main] Player SgnIn Selected "<<endl;
           string uname;
          cout<<"Enter username : ";
           cin>>uname;
           bool logged=false;
           for(int i=0;i<playerCount;i++){
            if( players[i].getUsername()==uname ){
                if(players[i].SignIn()){
                         cout<<"Player : "<<players[i].getName()<<"\n LogIN successfully  "<<endl;
                logged = true;
                }else{
                    cout<<"Inavalid Info "<<endl;
                }
                 break;

            }
           
           }
           if(!logged){ //logged ko false sa true krna
                    cout<<"Invalid Player "<<endl;
           }
        }
        else if(choice==3){
            cout<<"[Main] Coach SignUp Selected "<<endl;
            Coaches[coachesCount].SignUp();
            coachesCount++;
        }
         else if(choice==4){
            cout<<"[Main] Coach SignIn Selected "<<endl;
           string cname;
           cout<<"Enter Username : ";
           cin>>cname;
           bool logged =false;
           for(int i=0;i<coachesCount;i++){
            if(Coaches[i].getUsername()==cname && Coaches[i].SignIn()){
                cout<<"Coach : "<<Coaches[i].getName()<<" \n logIn Successfully"<<endl;
                    logged =true;
                    break;

            }
           }
           if(!logged){
            cout<<"Invalid Coach logIN "<<endl;
           }

        }
        else if (choice==5){
            cout<<"[Main] create team Selected "<<endl;
            if(coachesCount==0){
                cout<<"No Coach available  >> Add Coach First : "<<endl;
                continue;

            }
            string tname;
            cout<<"Enter Team Name : ";
            cin>>tname;
            cout<<"Select Coach Index : "<<endl;
            for(int i=0;i<coachesCount;i++){
                cout<<i<<" . "<<Coaches[i].getName()<<endl;
            }
            int idx;
            cout<<"Enter Index Of Coach ";
            cin>>idx;
            if(idx<0|| idx >coachesCount){
                cout<<"Invalid Coach \n ";
                continue;
            }


            Team t(tname,Coaches[idx]);
            league.AddTeam(t);
        }
        else if(choice==6){
            cout<<"[Main] Add Player to team Selected "<<endl;
            if(playerCount==0){
                cout<<"No Player available "<<endl;
                continue;
            }
            cout<<"select Player Index : "<<endl;
            for(int i=0;i<playerCount;i++){
                cout<<i<<" . "<<players[i].getName()<<endl;
            }
            int pidx;
            cout<<"Select player Index : ";
            cin>>pidx;
            int tidx;
            cout<<"Select Teams Index from (0->4) : ";
            cin>>tidx;

            league.AddPlayerToTeam(tidx,players[pidx]);  // proper encapsulated call
        }
        else if(choice==7){
            cout<<"[Main] Display Teams Selectd ";
            league.DisplayTeam(); /// cascade call
        }
        else if (choice==8){
            cout<<"[Main] Play Match Selectd "<<endl;
            int t1,t2;
            cout<<"Enter team->1 Index ";
            cin>>t1;
              cout<<"Enter team->2 Index ";
            cin>>t2;
            league.playMatch(t1,t2);

        }
        else if(choice==9){
            cout<<"[Main] Show Best Player Selected"<<endl;
            league.ShowBestPlayer(); // operator+
        }
            else if(choice==10){
            cout<<"[Main] Show league Winner Selected"<<endl;
            league.ShowLeagueWinner();// operator+
        }
               else if(choice==11){
            cout<<"[Main] Save league Selected"<<endl;
            league.SaveLeague();
        }
                  else if(choice==12){
            cout<<"[Main] Load league Selected"<<endl;
            league.LoadLeague();
        }

                   else if(choice==13){
           cout<<RED<<"Program End Shukr "<<RESET<<endl;
           break;
        }   
        else
        cout<<RED<<"Inavlid Choice "<<RESET<<"...> Enter Again"<<endl;
    }

    delete[] players;
    delete[] Coaches;
    

    return 0;
}
