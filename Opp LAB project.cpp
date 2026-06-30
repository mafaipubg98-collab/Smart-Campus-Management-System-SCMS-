#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

class Student
{
private:
    int id;
    char name[30];
    char department[30];
    float cgpa;

public:
    void input()
    {
        cout<<"Enter Student ID: ";
        cin>>id;

        cin.ignore();

        cout<<"Enter Name: ";
        cin.getline(name,30);

        cout<<"Enter Department: ";
        cin.getline(department,30);

        cout<<"Enter CGPA: ";
        cin>>cgpa;
    }

    void display()
    {
        cout<<"\nID: "<<id;
        cout<<"\nName: "<<name;
        cout<<"\nDepartment: "<<department;
        cout<<"\nCGPA: "<<cgpa<<endl;
    }

    int getID()
    {
        return id;
    }

    void addRecord()
    {
        ofstream file("student.dat",ios::binary|ios::app);
        file.write((char*)this,sizeof(Student));
        file.close();

        cout<<"\nRecord Saved Successfully.\n";
    }

    void showAll()
    {
        ifstream file("student.dat",ios::binary);

        Student s;

        while(file.read((char*)&s,sizeof(Student)))
        {
            cout<<"\n---------------------";
            s.display();
        }

        file.close();
    }

    void searchRecord()
    {
        int sid;
        bool found=false;

        cout<<"Enter Student ID: ";
        cin>>sid;

        ifstream file("student.dat",ios::binary);

        Student s;

        while(file.read((char*)&s,sizeof(Student)))
        {
            if(s.getID()==sid)
            {
                s.display();
                found=true;
                break;
            }
        }

        file.close();

        if(!found)
            cout<<"Record Not Found.\n";
    }

    void updateRecord()
    {
        int sid;
        bool found=false;

        cout<<"Enter Student ID to Update: ";
        cin>>sid;

        fstream file("student.dat",ios::binary|ios::in|ios::out);

        Student s;

        while(file.read((char*)&s,sizeof(Student)))
        {
            if(s.getID()==sid)
            {
                cout<<"\nEnter New Data\n";
                s.input();

                file.seekp(file.tellg()-streamoff(sizeof(Student)));
                file.write((char*)&s,sizeof(Student));

                found=true;
                break;
            }
        }

        file.close();

        if(found)
            cout<<"Record Updated Successfully.\n";
        else
            cout<<"Record Not Found.\n";
    }

    void deleteRecord()
    {
        int sid;
        bool found=false;

        cout<<"Enter Student ID to Delete: ";
        cin>>sid;

        ifstream file("student.dat",ios::binary);
        ofstream temp("temp.dat",ios::binary);

        Student s;

        while(file.read((char*)&s,sizeof(Student)))
        {
            if(s.getID()!=sid)
                temp.write((char*)&s,sizeof(Student));
            else
                found=true;
        }

        file.close();
        temp.close();

        remove("student.dat");
        rename("temp.dat","student.dat");

        if(found)
            cout<<"Record Deleted Successfully.\n";
        else
            cout<<"Record Not Found.\n";
    }
};

int main()
{
    Student s;
    int choice;

    do
    {
        cout<<"\nSMART CAMPUS MANAGEMENT SYSTEM\n";
        cout<<"1. Add Student\n";
        cout<<"2. Display All Students\n";
        cout<<"3. Search Student\n";
        cout<<"4. Update Student\n";
        cout<<"5. Delete Student\n";
        cout<<"6. Exit\n";
        cout<<"Enter Choice: ";
        cin>>choice;

        switch(choice)
        {
        case 1:
            s.input();
            s.addRecord();
            break;

        case 2:
            s.showAll();
            break;

        case 3:
            s.searchRecord();
            break;

        case 4:
            s.updateRecord();
            break;

        case 5:
            s.deleteRecord();
            break;

        case 6:
            cout<<"\nThank You!\n";
            break;

        default:
            cout<<"\nInvalid Choice!\n";
        }

    }while(choice!=6);

    return 0;
}