#include<iostream>
#include<string>
#include<fstream>
#include<sstream>
#include<iomanip>
using namespace std;

class Pharmacy {
public:
    string mFILE = "data/medicines.txt";
    string tempFILE = "data/temp.txt";

    void addMedicine() {
        string mName, mQuantity, expDate;
        cout << "Enter medicine name: ";
        cin >> mName;
        cout << "Enter medicine quantity: ";
        cin >> mQuantity;
        cout << "Enter expiry date (YYYY-MM-DD): ";
        cin >> expDate;

        // making id for new medicine
        string line, lastLine = "0";
        int lastId = 0;
        ifstream in(mFILE);
        while(getline(in, line)) {
            if(!line.empty()) {
                lastLine = line;
            }
        }
        in.close();
        stringstream s(lastLine);
        s >> lastId;
        int newId = lastId + 1;
        

        // writing data into file
        ofstream out(mFILE, ios :: app);
        out << newId << ',' << mName << ',' << mQuantity << ',' << expDate << '\n';

        cout << "Medicine added successfully" << endl;
    }

    void viewAllMedicines() {
        // reading data from Medicines .txt
        
        ifstream in;
        in.open(mFILE);
        if(in) {

            string data, mId, mName, mQuantity, expDate;
            stringstream s;

            cout << "+-------------+-------------------------+----------+---------------+" << endl;
            cout << "| Medicine Id | Name                    | Quantity | Expairy date  |" << endl;    // 13, 25, 10, 15
            cout << "+-------------+-------------------------+----------+---------------+" << endl;

            while(getline(in, data)) {
                s.clear();
                s.str(data);
                
                getline(s, mId, ',');
                getline(s, mName, ',');
                getline(s, mQuantity, ',');
                getline(s, expDate, ',');

                // display data 
                cout << "| " << left << setw(11) << mId << " |";
                cout << " " << left << setw(23) << mName << " |";
                cout << " " << left << setw(8) << mQuantity << " |";
                cout << " " << left << setw(13) << expDate << " |" << endl;
            }
            cout << "+-------------+-------------------------+----------+---------------+" << endl << endl;
            in.close();
        } else {
            cout << "No recort to find yet !" << endl;
        }
    }   

    bool validMedicine(string id) {
        string data, mId;
        stringstream s;
        ifstream in;
        in.open(mFILE);
        while (getline(in, data)) {
            s.clear();
            s.str(data);

            getline(s, mId, ',');

            if(mId == id) {
                in.close();
                return true;
            }    
        }
        in.close();
        cout << "Medicine does not exist !" << endl;
        return false;
    }

    void updateMedicine() {
        string id;
        cout << "Enter medicine id: ";
        cin >> id;
        
        if(validMedicine(id)) {
            ofstream outNew(tempFILE);
            ifstream in;
            in.open(mFILE);

            stringstream s;
            string data, mId;
            while (getline(in, data)) {
                s.clear();
                s.str(data);
                getline(s, mId, ',');
                
                if(mId == id) {
                    string newName, newQuantity, expDate;
                    cout << "Enter new name of medicine: ";
                    cin.ignore(); // clear buffer
                    getline(cin, newName);
                    cout << "Enter new quantity: ";
                    cin >> newQuantity;
                    cout << "Enter expiry date (YYYY-MM-DD): ";
                    cin >> expDate;
                    outNew << id << ',' << newName << ',' << newQuantity << ',' << expDate << '\n';

                    cout << "Medicine update sussessfully !" << endl;
                } else {
                    outNew << data << '\n';
                }
            }
            outNew.close();
            in.close();

            remove(mFILE.c_str());      // both funs takes literals so .c_str() is converting the mFILE value into literal 
            rename(tempFILE.c_str(), mFILE.c_str());
            
        } else {
            cout << "Medicine does not exist" << endl;
        }
    }
};