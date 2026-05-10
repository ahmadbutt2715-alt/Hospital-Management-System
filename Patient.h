#include<iostream>
#include<string>
#include<fstream>
#include<sstream>
#include<iomanip>
using namespace std;

class Patient {
public:
    string pFILE = "data/patients.txt";

    void addPatient () {
        cin.ignore();   // ignore newline character cause by cin in main while function call
        string name;
        cout << "Enter patient name: ";
        getline(cin, name);

        int age;
        cout << "Enter patient age: ";
        cin >> age;
        if(age < 1) {
            while (age < 1) {
                cout << "Please enter valid age!" << endl;
                cout << "Enter patient age: ";
                cin >> age;
            }
        }
        
        
        cin.ignore();

        string gender;
        cout << "Enter patient gender: ";
        getline(cin, gender);
        

        // making id for new patient
        string line, lastLine = "0";
        int lastId = 0;
        ifstream in(pFILE);
        while(getline(in, line)) {
            if(!line.empty()) {
                lastLine = line;
            }
        } 
        in.close();
        stringstream s(lastLine);
        s >> lastId;        // here we will get an int value, s reads upto 1st non int character
        int newId = lastId + 1;

        // writing data into file
        ofstream out(pFILE, ios :: app);   // open in append mode to save file from truncate
        out << newId << "," << name << "," << age << "," << gender << "\n"; 
        out.close();

        cout << "Patient added successfully !" << endl << endl;
    }

    void viewPatients () {
       
        ifstream in;
        in.open(pFILE);
        if(in) {
            cout << "+------------+-------------------------+-----+-------------+" << endl;
            cout << "| Patient Id | Name                    | Age | Gender      |" << endl;    // 12, 25, 5, 13
            cout << "+------------+-------------------------+-----+-------------+" << endl;

            string data;
            stringstream s;
            string idStr, name, ageStr, gender;
            while(getline(in, data)) {
                s.clear();
                s.str(data);
                getline(s, idStr, ',');     //this will give string
                getline(s, name, ',');
                getline(s, ageStr, ',');
                getline(s, gender, ',');

                int id = stoi(idStr);   //converting string into int
                int age = stoi(ageStr);

                cout << "| " << left << setw(10) << id << " |";
                cout << " " << left << setw(23) << name << " |";
                cout << " " << left << setw(3) << age << " |";
                cout << " " << left << setw(11) << gender << " |" << endl;
            }
            cout << "+------------+-------------------------+-----+-------------+" << endl << endl;
            in.close();
        } else {
            cout << "No record to show yet !" << endl;
        }

            
        }
    void checkPatient () {
        ifstream in;
        in.open(pFILE);
        if (in) {
            int tarId;
            cout << "Enter patient id to find: ";
            cin >> tarId;

            // string querry = "SELECT * FROM Patients WHERE id = '"+ to_string(tarId) +"' ";

            string idStr, name, ageStr, gender;
            string data;
            stringstream s;
            bool found = false;
            while (getline(in, data)) {
                s.clear();
                s.str(data);
                getline(s, idStr, ',');     //this will give string
                getline(s, name, ',');
                getline(s, ageStr, ',');
                getline(s, gender, ',');

                int id = stoi(idStr);       //converting string into int
                int age = stoi(ageStr);

                if(tarId == id) {
                    found = true;
                    cout << "+------------+-------------------------+-----+-------------+" << endl;
                    cout << "| Patient Id | Name                    | Age | Gender      |" << endl;
                    cout << "+------------+-------------------------+-----+-------------+" << endl;

                    cout << "| " << left << setw(10) << id << " |";
                    cout << " " << left << setw(23) << name << " |";
                    cout << " " << left << setw(3) << age << " |";
                    cout << " " << left << setw(11) << gender << " |" << endl;

                    cout << "+------------+-------------------------+-----+-------------+" << endl;
                }
            }
            in.close();
            if(!found) {
                cout << "Patient does not exist !" << endl;
            }
        } else {
            cout << "No record to find yet !" << endl;
        }
    }
};