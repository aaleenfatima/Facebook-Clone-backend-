#include<iostream>
#include<fstream>
#include<ctime>
#include <chrono>
using namespace std;

class Memory;
class object;
class User;
class Page;
class Post;
class Comment;
class PostContent;
class Activity;

//------------------------------------------------HELPER CLASS----------------------------------------------------
class helper{
public:
    static int StringLength(char* str)
    {
        int stringLen = 0;
        for (char* temp = str; *temp != '\0'; temp++)
            stringLen++;

        return stringLen;

    }
    static void StringCopy(char*& dest, char*& src) {
        char* tempDest = dest;
        for (char* tempSrc = src; *tempSrc != '\0'; tempSrc++, tempDest++)
        {
            *tempDest = *tempSrc;
        }
        *tempDest = '\0';
    }
    static char* GetStringFromBuffer(char* buffer)
    {
        int strLen = StringLength(buffer);
        char* str = 0;
        if (strLen > 0)
        {
            str = new char[strLen + 1];
            StringCopy(str, buffer);
        }
        return str;
    }
};
    //----------------------------------------------DATE CLASS-----------------------------------------------------
    /////////////////////////////////////////////////phase 2///////////////////////////////////////////////////////
class Date {
    int day;
    int month;
    int year;
    
public:
    static Date CurrentDate;
    Date(int newday = 0, int newmonth = 0, int newyear = 0) {
        day = newday;
        month = newmonth;
        year = newyear;
    }
    void setdate(ifstream& fin) {
        fin >> day >> month >> year;
    }
    void printdate() {
        if (day == CurrentDate.day && month == CurrentDate.month && year == CurrentDate.year)
            cout << "(1h)";
        else
            cout << " (" << day << " " << month << " " << year << ")";
    }
    int getday() {
        return day;
    }
    int getmonth() {
        return month;
    }
    int getyear() {
        return year;
    }
    bool comparedate(Date rhs) {
        if (rhs.year != year || rhs.month != month)
            return false;
        else if (rhs.day > day || rhs.day < day - 2)
            return false;
        else 
            return true;

    }
};
Date Date::CurrentDate(17, 4, 2024);

//----------------------------------------------POST CLASS------------------------------------------------------
  /////////////////////////////////////////////////phase 2////////////////////////////////////////////////////////
class Post {
    char* ID;
    object* SharedBy;
    char* Text;
    Date SharedDate;
    object** LikedBy;
    Comment** comments;
    PostContent* content;
public:
    Post() {
        ID = 0;
        SharedBy = 0;
        Text = 0;
        LikedBy = new object * [10];
        for (int i = 0;i < 10;i++) {
            LikedBy[i] = 0;
        }
        comments = 0;
        content = 0;
    }
    
     Post( char* newtext, char* postID, object* current);  //overloaded constructor for share memory
    
    void ReadDataFromFile(ifstream& fin) {
        char buffer[100];
        fin >> buffer;
        ID = helper::GetStringFromBuffer(buffer);
        SharedDate.setdate(fin);
        fin.getline(buffer, 100);
        Text = helper::GetStringFromBuffer(buffer);
    }
    void SetSharedBy(object* obj) {
        SharedBy = obj;
    }
   /* void SetText(char* rhs) {
        Text = rhs;
    }
    void SetID(char* id) {
        ID = id;
    }
    void setDate(Date rhs) {
        SharedDate = rhs;
    }
    void setContent(PostContent* ptr) {
        content = ptr;
    }*/
    void AddLikedBy(object* obj) {
        for (int i = 0;i < 10;i++) {
            if (LikedBy[i] == 0) {
                LikedBy[i] = obj;
                break;
            }
        }
    }
    bool findID(char* rhsID) {
        int i = 0;
        while (ID[i] != '\0' || rhsID[i] != '\0') {
            if (ID[i] != rhsID[i]) {
                return 
                    false;
            }
            i++;
        }
        return true;
    }
    char* getID() {
        return ID;
    }
    Date getdate() {
        return SharedDate;
    }
   virtual void Print(); //polymorphysm for memory
    void ViewLikedList();
    void printComments();

    //------------PHASE 3-----------------------PHASE 3------------------------PHASE 3--------------------------
    void AddComment(Comment*ptr) {
        if (comments == 0) {
            comments = new Comment * [10];
            for (int i = 0;i < 10;i++) {
                comments[i] = 0;
            }
            comments[0] = ptr;
        }
        else
            for (int i = 0;i < 10;i++) {
                if (comments[i] == 0) {
                    comments[i] = ptr;
                    break;
                }
            }
    }
    void AddContent(PostContent* ptr) {
        content = ptr;
    }
    
    virtual ~Post() {
        if (ID != nullptr) {
            delete[] ID;
            ID = nullptr;
        }
        if (comments != nullptr) {
            for (int i = 0; i < 10 && comments[i] != nullptr; i++) {
                delete comments[i];
                comments[i] = nullptr;
            }
            delete[] comments;
            comments = nullptr;
        }
        if (content != nullptr) {
            delete content;
            content = nullptr;
        }
        if (LikedBy != nullptr) {
            delete[] LikedBy;
            LikedBy = nullptr;
        }
    }
};
//-----------------------------------------------MEMORY CLASS-----------------------------------------------------
///////////////////////////////////////////////// PHASE 3 ////////////////////////////////////////////////////////
class Memory :public Post {
    Post* orignalPost;
public:
   
   Memory(Post* rhs) {
       orignalPost = rhs;

   }
   Memory(Post* oldptr, char* text, char* postID,User* user); //overloaded constructor
 
    void print() { //view memory
        
        Date date = this->orignalPost->getdate();
       int y= date.getyear();
       int Y = Date::CurrentDate.getyear();
         cout <<endl<< Y - y << " years ago: ";
         orignalPost->Print();
         orignalPost->printComments();
        
    }
    void Print() { //polymorphism
        cout << "\n~~~Shared a memory:~~~~";
        Post::Print();
        Date date = this->orignalPost->getdate();
        int y = date.getyear();
        int Y = Date::CurrentDate.getyear();
        cout << Y - y << " years ago:...... ";
        orignalPost->Print();
    }
    ~Memory() {

    }
};
//-----------------------------------------------OBJECT CLASS-----------------------------------------------------
 //////////////////////////////////////////////////phase 2/////////////////////////////////////////////////////////
class object {
    char* ID;
protected:
    Post** Timeline;
public:
    object() {
        ID = 0;
        Timeline = 0;
    }
    void virtual printinfo() { //polymorphism
        cout << ID;
    }
    void AddtoTimeline(Post* rhs) {
            if(Timeline==0) {
                Timeline = new Post * [10];
                for (int i = 0;i < 10;i++) {
                    Timeline[i] = 0;
                }
                Timeline[0] = rhs;
            }
            else 
                for (int i = 0;i < 10;i++) {
                    if (Timeline[i] == 0) {
                        Timeline[i] = rhs;
                        break;
                    }
                }
        
    }
    void setID(char* rhs) {
        ID = helper::GetStringFromBuffer(rhs);
    }
    char* getID() {
        return ID;
    }
    void ViewTimeline() {
        if (Timeline == 0) {
            /*cout << "\nTimeline is empty" << endl;*/
            return;
        }
        int i = 0;
        while (Timeline[i] != 0) {
                Timeline[i]->Print();
                Timeline[i]->printComments();
                i++;
            }
        
    }
//---------------PHASE 3-------------------------------PHASE 3----------------------------PHASE 3---------------
    void PrintLatestPost() {
        object* obj = this;
        if (obj->Timeline != nullptr) {
            int j = 0;
            while (obj->Timeline[j] != nullptr) {
                Post* post = obj->Timeline[j];
                Date date = post->getdate();
                bool ans = Date::CurrentDate.comparedate(date);
                if (ans) {
                    post->Print();
                    post->printComments();
                    cout << endl;
                }
                j++;
            }
        }
    }
    ~object() {
        if (ID) {
            delete[] ID;
            ID = 0;
        }
        if (Timeline != nullptr) {
            int i = 0;
            while (Timeline[i] != nullptr) {
                delete Timeline[i];
                Timeline[i] = nullptr;
                i++;
            }  
            delete[] Timeline;
            Timeline = nullptr;
        }
    }
   
};
//--------------------------------------------------------------------------------------------------------------
//-----------------------------------------------PAGE CLASS-----------------------------------------------------
//--------------------------------------------------------------------------------------------------------------
class Page: public object
{
    char* Title;
public:
    Page() {
        Title = 0;
    }
    void ReadDataFromFile(ifstream& fin) {
        char buffer[100];
        fin >> buffer;
        setID(buffer);
        fin.getline(buffer, 100);
        Title = helper::GetStringFromBuffer(buffer);
    }
    void printinfo() {
        object::printinfo();
        cout <<" " << Title;
    }
    bool findID(char* rhsID) {
        int i = 0;
        char* ID = getID();
        while (ID[i] != '\0' || rhsID[i] != '\0') {
            if (ID[i] != rhsID[i]) {
                return false;
            }
            i++;
        }
        return true;
    }
    ~Page() {
        if(Title)
        delete Title;
    }
};
   //--------------------------------------------------------------------------------------------------------------
   //------------------------------------------------USER CLASS----------------------------------------------------
   //--------------------------------------------------------------------------------------------------------------
 class User: public object
 {

    char* Fname;
    char* Lname;
   User** FriendList;  //null or 10 pointers max
   Page** LikedPages; //null or 10 pointers max
   int size; //friendlist, and liked pgs size
   
    public:
        User() {
            Fname = 0;
            Lname = 0;
            size = 10;
            FriendList = new User * [size];
            for (int i = 0;i < size;i++) {
                FriendList[i] = nullptr;
            }
            LikedPages = new Page * [size];
            for (int i = 0;i < size;i++) {
                LikedPages[i] = nullptr;
            }
        }
        void AddFriend(User*& newfriend) {
            for (int i = 0;i < size;i++) {
                if (FriendList[i] == 0) {
                    FriendList[i] = newfriend;
                    break;
                }
            }
        }
       
    void LikedPage(Page*& likepg) {
        for (int i = 0;i < size;i++) {
            if (LikedPages[i] == 0) {
                LikedPages[i] = likepg;
                break;
            }
        }

    }
    void ReadDataFromFile(ifstream& fin) {
        char buffer[100];
        fin >> buffer;
        setID(buffer);
        fin >> buffer;
        Fname = helper::GetStringFromBuffer(buffer);
        fin >> buffer;
        Lname = helper::GetStringFromBuffer(buffer);
    }
    bool findID(char* rhsID) {
        int i = 0;
        char* ID = getID();
        while (ID[i] != '\0' || rhsID[i] != '\0') {
            if (ID[i] != rhsID[i]) {
                return false;
            }
            i++;
        }
        return true;
    }
    void printinfo() {
        object::printinfo();
        cout << " "<<Fname << " " << Lname;
    }
    void ViewFriendList() {
        int i = 0;
        while (FriendList[i] != 0) {
            FriendList[i]->printinfo();
            cout << endl;
            i++;

        }
    }
    void ViewLikedPages() // iterate through pointers, call list view
    {
        for (int i = 0;i < size;i++) {
            if (LikedPages[i] != 0) {
                LikedPages[i]->printinfo();
                cout << endl;
            }
        }
    }
    //---------------PHASE 3-------------------------------PHASE 3----------------------------PHASE 3-----------------------------
    void ViewHome() {
      
        for (int i = 0; FriendList[i] != nullptr; i++) {
            FriendList[i]->PrintLatestPost();
        }
        for (int i = 0; LikedPages[i] != nullptr; i++) {
            LikedPages[i]->PrintLatestPost();
        }
    }
   void ViewMemory() {
        cout << "\nWe hope you enjoy looking back and sharing your memories on Facebook, from the most recent to those long ago." << endl;
        cout << "\nOn this day ";
        for (int i = 0;Timeline[i] != nullptr;i++)
        {
            Memory* memptr = new Memory(this->Timeline[i]);
            Date date = this->Timeline[i]->getdate();
            if (date.getmonth() == Date::CurrentDate.getmonth() && date.getday() == Date::CurrentDate.getday() && date.getyear() != Date::CurrentDate.getyear())
                memptr->print();
        }
   }
 
   ~User() {
       if (Fname != nullptr) {
           delete[] Fname;
           Fname = nullptr;
       }
       if (Lname != nullptr) {
           delete[] Lname;
           Lname = nullptr;
       }
       // Deallocate memory for FriendList
       if (FriendList != nullptr) {
           delete[] FriendList;
           FriendList = nullptr;
       }
       // Deallocate memory for LikedPages
       if (LikedPages != nullptr) {
           delete[] LikedPages;
           LikedPages = nullptr;
       }
       
   }
   
}; 
  //-----------------------------------------------COMMENT CLASS-----------------------------------------------------
  //////////////////////////////////////////////////phase 3/////////////////////////////////////////////////////////
  class Comment {
      object* commentby;
      char* Text;
  public:
      void SetValues(object* rhs,char* rhs2) {
          commentby = rhs;
          Text = rhs2;
      }
      void printinfo() {
          commentby->printinfo();
          cout << ": "<<Text;
      }
      ~Comment() {
          if (Text) {
              delete Text;
          }
      }
  };
  //------------------------------------POST CONTENT + ACTIVTY---------------------------------------------------
  /////////////////////////////////////////// PHASE 3 ////////////////////////////////////////////////////////////
  class PostContent {
  public:
      virtual void printinfo() = 0;
      virtual ~PostContent() {

      }
  };
  class Activity :public PostContent {
      int type;
      char* value;
  public:
      Activity() {
          type = 0;
          value = 0;
      }
      void SetValues(int rhs, char* rhs2) {
          type = rhs;
          value = rhs2;
      }
      void printinfo() {
          if (type == 1) {
              cout << " is feeling";
          }
          else if (type == 2) {
              cout << " is Thinking About";
          }
          else if (type == 3) {
              cout << " is Making";
          }
          else if (type == 4) {
              cout << " is Celebrating";
          }
          else
              cout << " ";

          cout << value;
      }
      ~Activity() {
          if(value)
          delete value;
      }
  };
  //------------------------------------POST PRINT---------------------------------------------------

  void Post::Print() {
      cout << endl;
      SharedBy->printinfo();
      if (content != nullptr)
          content->printinfo();
      SharedDate.printdate();
      cout << " \n--" << " " << Text << endl;
      cout << endl;
  }
  void Post::printComments() {
      if (comments == 0) {
          cout << "\t~no comments yet" << endl;
          return;
      }
      int i = 0;
      while (comments[i] != 0) {
          cout << "\t~";
          comments[i]->printinfo();
          cout << endl;
          i++;
      }
  }

void Post::ViewLikedList() {
      cout << "Post liked by: " << endl << endl;
      if (LikedBy[0] == 0) {
          cout << "no likes" << endl;
          return;
      }
      int i = 0;
      while (LikedBy[i] != 0) {
          LikedBy[i]->printinfo();
          cout << endl;
          i++;

      }
 }

  //--------------------------------SHARE MEMORY FUNCTION----------------------------------------------
  //////////////PHASE 3////////////////////////PHASE3/////////////////////////////PHASE3///////////////

    Memory::Memory(Post* oldptr, char* text, char* postID, User* user):Post(text,postID,user) {
        orignalPost = oldptr;
    }
 
     Post::Post(char* newtext,char* postID, object* current)
    {
        SharedBy = current;
        SharedDate = Date::CurrentDate;
        ID = postID;
        Text = newtext;
        content = 0;
        LikedBy = 0;
        comments = 0;
    }
//--------------------------------------------------------------------------------------------------------------
//--------------------------------------------CONTROLLER CLASS--------------------------------------------------
//--------------------------------------------------------------------------------------------------------------

class Controller {

    User** AllUsers;
    Page** AllPages;
    Post** AllPosts;
     int totalU, totalPg, totalP, totalC, totalA;
public:

    User* SearchUserByID(char* ID) {
        bool ans;
        for (int i = 0;i < totalU;i++) {
           ans  = AllUsers[i]->findID(ID);
           if (ans)
               return AllUsers[i];
        }
        return NULL;
    }
    Page* SearchPageByID(char* ID) {
        bool ans;
        for (int i = 0;i < totalPg;i++) {
            ans = AllPages[i]->findID(ID);
            if (ans)
                return AllPages[i];
        }
        return NULL;
    }

    void LoadAllUser(const char* filename) {
        ifstream fin;
        fin.open(filename);
        fin >> totalU;
        AllUsers = new User * [totalU];
        for (int i = 0;i < totalU;i++) {
            AllUsers[i] = new User();
         AllUsers[i]->ReadDataFromFile(fin);
        }
        fin.close();
    }
    void LoadAllPages(const char* filename) {
        ifstream fin;
        fin.open(filename);
        fin >> totalPg;
        AllPages = new Page * [totalPg];
        for (int i = 0;i < totalPg;i++) {
            AllPages[i] = new Page();
            AllPages[i]->ReadDataFromFile(fin);
        }
    }
    
   void LinkUsersAndPages() {
       ifstream fin;
       fin.open("link.txt");
       char buffer[10];
       User* temp2;
       Page* temp3;
       fin >> buffer;
       while (strcmp(buffer, "-1")) {
           char* user = helper::GetStringFromBuffer(buffer);
           User* temp = SearchUserByID(user);
           fin >> buffer;

           while (strcmp(buffer, "-1"))
           {
               char* friendID = helper::GetStringFromBuffer(buffer);
               temp2 = SearchUserByID(friendID);
               temp->AddFriend(temp2);
               fin >> buffer;
           }
           fin >> buffer;
           while (strcmp(buffer, "-1"))
           {
               //Page’s Association same as above.
               char* likedpages = helper::GetStringFromBuffer(buffer);
               temp3 = SearchPageByID(likedpages);
               temp->LikedPage(temp3);
               fin >> buffer;
           }
           fin >> buffer;
       }
    }
   void LoadData()
    {
        LoadAllUser("Users.txt"); 
        LoadAllPages("Pages.txt"); 
        LinkUsersAndPages();
        LoadAllPosts("phase2.txt");
        LoadAllComments("comments.txt");
        LoadAllActivities("activities.txt");
    }
   void Run() {
       cout << "\nCommand:   Set current System Date 17 4 2024" << endl;
       /*cout << "System Date:  ";
       Date::CurrentDate.printdate();*/
       cout << "\n--------------------------------------------------------------------------------------------------" << endl;
       cout << "\nCommand: set current user as u7" << endl;
       char user[10] = "u7";
       User* current;
       current = SearchUserByID(user);
           current->printinfo();
       cout << " successfully set as Current User" << endl;
       cout << "--------------------------------------------------------------------------------------------------" << endl;
       cout << "\nCommand: View friendlist." << endl;
       current->ViewFriendList();
       cout << "--------------------------------------------------------------------------------------------------" << endl;
       cout << "\nCommand: View liked Pages." << endl;
       current->ViewLikedPages();
       cout << "--------------------------------------------------------------------------------------------------" << endl;
       cout << "\nCommand: View Timeline." << endl;
      current->ViewTimeline();
      cout << "--------------------------------------------------------------------------------------------------" << endl;
      cout << "\nCommand: ViewLikedList(post5)" << endl;
      char postid[10] = "post5";
      Post* postPtr = SearchPostbyID(postid);
      postPtr->ViewLikedList();
      cout << "--------------------------------------------------------------------------------------------------" << endl;
      cout << "\nCommand: Likepost(current)" << endl;
      postPtr->AddLikedBy(current);
      cout << "\nCommand: ViewLikedList(post5)" << endl;
      postPtr->ViewLikedList();
      cout << "--------------------------------------------------------------------------------------------------" << endl;
      cout << "\nCommand: view Page(p1): " << endl;
      char page[10] = "p1";
      Page* currentPage = SearchPageByID(page);
      currentPage->ViewTimeline();
      cout << "--------------------------------------------------------------------------------------------------" << endl;
      cout << "Command: View Home:" << endl;
      current->ViewHome();
      cout << "--------------------------------------------------------------------------------------------------" << endl;
      cout << "\nCommand: AddComment(post8,thanks for the wishes)." << endl;
      Comment* ptr = new Comment();
      char buffer[10] = "post8";
      Post* Pptr = SearchPostbyID(buffer);
      Pptr->AddComment(ptr);
      char value[50] = "Thanks for the wishes";
      char* text = helper::GetStringFromBuffer(value);
      ptr->SetValues(current, text);
      cout << "\nCommand: ViewPost(post8)" << endl;
      Pptr->Print();
      Pptr->printComments();
      cout << "--------------------------------------------------------------------------------------------------" << endl;
      cout << "Command: See your memories" << endl;
      current->ViewMemory();
      cout << "\n--------------------------------------------------------------------------------------------------" << endl;
      cout << "Command: share your memory" << endl;
     char buffer2[10] = "post10";
     Pptr = SearchPostbyID(buffer2);
     char buffer3[60] = "Never thought I will be specialist in this field...";
     char newId[10] = "post13";
     char* id = helper::GetStringFromBuffer(newId);
     Memory* memPtr = new Memory(Pptr,buffer3,id,current);    
     current->AddtoTimeline(memPtr);
     current->ViewTimeline();
      cout << "\n--------------------------------------------------------------------------------------------------------" << endl;
      cout << "\nCommand: set current user as u11" << endl;
      char user2[10] = "u11";
      User* current2;
      current2 = SearchUserByID(user2);
      current2->printinfo();
      current2->ViewTimeline();
   
   }
   //------------------------PHASE 2----------------PHASE2-----------------PHASE2-----------------------------------
   void LoadAllPosts(const char* filename) {
       ifstream fin;
       fin.open(filename);
       fin >> totalP;
       AllPosts = new Post * [totalP];
       for (int i = 0;i < totalP;i++) {
           AllPosts[i] = new Post();
           AllPosts[i]->ReadDataFromFile(fin);
           char buffer[10];
           fin >> buffer;
           object* ptr = SearchObjbyID(buffer);
           AllPosts[i]->SetSharedBy(ptr);
           ptr->AddtoTimeline(AllPosts[i]);
           fin >> buffer;
           while (strcmp(buffer, "-1")) {
               ptr = SearchObjbyID(buffer);
               AllPosts[i]->AddLikedBy(ptr);
               fin >> buffer;
            }
       }
   }
   Post* SearchPostbyID(char*ID) {
       bool ans;
       for (int i = 0;i < totalU;i++) {
           ans = AllPosts[i]->findID(ID);
           if (ans)
               return AllPosts[i];
       }
       return NULL;
   }
   object* SearchObjbyID(char* ID) {
       if (ID[0] == 'u') {
           User* user = SearchUserByID(ID);
           return user;
       }
       else if (ID[0] == 'p') {
           Page* pg = SearchPageByID(ID);
           return pg;
       }
       else
           return NULL;
   }
   //------------------------PHASE 3----------------PHASE 3-----------------PHASE 3-----------------------------------
   void LoadAllComments(const char* filename) {
       ifstream fin;
       fin.open(filename);
       fin >> totalC;
       char buffer[100];
       for (int i = 0;i < totalC;i++) {
           Comment* ptr = new Comment();
           fin >> buffer;
           Post* Pptr = SearchPostbyID(buffer);
           Pptr->AddComment(ptr);
           fin >> buffer;
           object* commentby = SearchObjbyID(buffer);
           fin.getline(buffer,100);
           char* text = helper::GetStringFromBuffer(buffer);
           ptr->SetValues(commentby,text);
       }
   }
   void LoadAllActivities(const char* filename) {
       ifstream fin;
       fin.open(filename);
       fin >> totalA;
       char buffer[50];
       for (int i = 0;i < totalA;i++) {
           Activity* ptr = new Activity();
           fin >> buffer;
           Post* Pptr = SearchPostbyID(buffer);
           int type;
           fin >> type;
           fin.getline(buffer, 50);
           char* value = helper::GetStringFromBuffer(buffer);
           ptr->SetValues(type, value);
           Pptr->AddContent(ptr);
       }
   }
    ~Controller() {
       for (int i = 0;i < totalU;i++) {
           delete  AllUsers[i];
       }
       delete[] AllUsers;
       for (int i = 0;i < totalPg;i++) {
           delete  AllPages[i];
       }
       delete[] AllPages;
       delete[] AllPosts;
    }

};

int main() {
    Controller mainApp;
    mainApp.LoadData();
    mainApp.Run();

}
