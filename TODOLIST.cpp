#include<iostream>
#include<vector>
#include<fstream>
#include<string>
#include<limits>
using namespace std;
class Task
{
public:
string name,dueDate,description;
bool complete;
Task(string n,string d,string desc, bool C= false):name(n),dueDate(d),description(desc),complete(C)
{
}
void display(int index)
const
{
cout<<index+1<<"."<<name<<endl;
cout<<"Due Date:"<<dueDate<<endl;
cout<<"Description:"<<description<<endl;
cout<<"Status:"<<(complete?"Completed":"Pending")<<endl;
}
void save(ofstream &out)
const
{
out<<name<<"\n"<<dueDate<<"\n"<<description<<"\n"<<complete<<"\n";
}
static bool load(ifstream &in,Task &t)
{
string n,d,desc;
bool c;
if(!getline(in,n))return false;
if(!getline(in,d))return false;
if(!(in>>c))return false;
in.ignore();
t=Task(n,d,desc,c);
return true;
}
};
int main()
{
vector<Task>tasks;
int choice;
ifstream infile("TODOLIST.cpp");
if(infile)
{
Task t("","","");
while (Task::load(infile,t))
{
tasks.push_back(t);
}
infile.close();
}
do
{
cout<<"\n--- TO-DO LIST MENU---\n";
cout<<"1.Add Task\n";
cout<<"2.Show Task\n";
cout<<"3.Mark Task Complete\n";
cout<<"4.Save & Exit\n";
cout<<"Enter choice:";
cin>>choice;
cin.ignore(numeric_limits<streamsize>::max(),'\n');
if(choice==1)
{
string name,due,desc;
cout<<"Finish Homeworkd:";
getline(cin,name);
cout<<"25-08-2025:";
getline(cin,due);
cout<<"Maths and Science:";
getline(cin,desc);
tasks.emplace_back(name,due,desc);
cout<<"Task added successfully!\n";
}
else if(choice==2)
{
if (tasks.empty())
{
cout<<"No tasks available.\n";
}
else
{
for(size_t i=0;i<tasks.size();i++)
{
tasks[i].display(i);
cout<<endl;
}
}
}
else if (choice==3)
{
int index;
cout<<"Enter task number to mark complete:";
cin>>index;
cin.ignore(numeric_limits<streamsize>::max(),'\n');
if(index> 0 && index<=(int)tasks.size())
{
tasks[index -1].complete=true;
cout<<" Task marked as complete!\n";
}
else
{
cout<<"Invalid task number.\n";
}
}
}
while(choice!=4);
ofstream outfile("TODOLIST.cpp");
if(!outfile.is_open())
{
cout<<"Error: Cannot open tasks.txt for saving!\n";
}
else
{
for(auto &t:tasks) t.save(outfile);
outfile.close();
cout<<"Tasks saved successfully!\n";
return 0;
}
}
