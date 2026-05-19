#include <iostream> 
#include <string> 
#include <fstream> 
#include <vector> 
#include <cctype>
#include <locale>
#include <algorithm>
#include <regex>

using std::cout; 
using std::string; 
using std::endl; 
using std::ifstream; 
using std::ofstream; 
using std::vector;
using std::sort;
using std::cin; 

class Contact {

    private:

        string name;
        string telefonNumber;
        string eMail;

    public:

        Contact(string Name, string number, string mail) : name(Name), 
        telefonNumber(number), eMail(mail) {}

    string getName() const {
        return name;
    }

    string getPhoneNumber() const {
        return telefonNumber;
    }

    string getMail() const {
        return eMail;
    }

     void showInfo() const {
        cout << "Name: " << name
        << " | Nummer: " << telefonNumber
        << " | E-Mail: " << eMail << endl;
    }
};

bool isValidEmail (const string& input) {
    std::regex pattern(R"(^[\w\.-]+@([\w-]+\.)+[\w-]{2,4}$)");
    return std::regex_match(input, pattern);
}

void addContact(vector<Contact>& list) {

        string name, telNumber, email;
        cout << "***** Kontakt hinzufügen ***** " << endl; 
        bool isDuplicate = false;    

        do { 
        isDuplicate = false;   
        cout << "Name: ";
        getline(cin, name);

        bool nameValid = true;

        for (int i = 0; i < name.size(); i++) {
            if (!isalpha(name[i]) && !isspace(name[i])) {
                nameValid = false;
                break;
            }
        }

        if (!nameValid || name.length() < 2 ) {
            cout << "Fehler: Name ungültig oder zu kurz! " << endl;
            name.clear();
            nameValid = false;
            continue;
        }
        cout << "Telefonnummer: "; 
        getline(cin, telNumber);

        
        bool numValid = true;
        for (int i = 0; i < telNumber.size(); i++) {
            if (!isdigit(telNumber[i])) {
                numValid = false;
                break;
            }
        }        
        if (!numValid || telNumber.empty() || telNumber.size() < 5) {
            cout << "Fehler: Ungültige Telefonnummer (zu kurz oder falsche Zeichen)!" << endl;
            telNumber.clear();
            continue;
        }
        
        cout << "E-Mail: ";
        getline(cin, email);

        if (!isValidEmail(email)) {
            cout << "Fehler: Das ist keine gültige E-Mail-Adresse!" << endl;
            email.clear();
            continue;
        }

        for (int s = 0; s < list.size(); s++) {
            if (name == list[s].getName() 
            && telNumber == list[s].getPhoneNumber() 
            && email == list[s].getMail()) {

                cout << "Der Kontakt existiert bereits!" << endl;
                isDuplicate = true;
                break;
            }   
        }
            if (isDuplicate) {
                continue;
            }
        
        if(name.empty() || telNumber.empty() || email.empty()) {
            cout << "Alle Felder müssen ausgefüllt sein!" << endl;
        }
        
    } while(name.length() < 2 || telNumber.empty() || telNumber.size() < 5 
    || !isValidEmail(email) || isDuplicate == true);

        list.emplace_back(Contact(name, telNumber, email));
        cout << "Kontakt wurde erfolgreich gespeichert!" << endl;
}


    void searchContact(vector<Contact>& check) {
    if (check.empty()) {
        cout << "Die Kontaktliste ist leer!" << endl;
        return; 
    }

    int searchOption = 0;
    string searchTerm;
    bool found = false;
    bool inputValid = false;

    cout << "\n**** Suche ****" << endl;
    cout << "1. Suche nach Name" << endl;
    cout << "2. Suche nach Telefonnummer" << endl;
    cout << "Auswahl: ";

    if (!(cin >> searchOption)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Ungültige Eingabe!" << endl;
        return;
    }
    cin.ignore(1000, '\n');

    if (searchOption == 1) {
        
        do {
            cout << "Gib den Namen ein: ";
            getline(cin, searchTerm);
            transform(searchTerm.begin(), searchTerm.end(), searchTerm.begin(), :: tolower);

            if (searchTerm.empty()) {
                cout << "Das Feld darf nicht leer sein!" << endl;
                continue;
            }

            inputValid = true;
            for (int i = 0; i < searchTerm.size(); i++) {
                if (!isalpha(searchTerm[i]) && !isspace(searchTerm[i])) {
                    cout << "Der Name darf nur aus Buchstaben bestehen!" << endl;
                    inputValid = false;
                    break;
                }
            }
        } while (!inputValid);


        for (int i = 0; i < check.size(); i++) {

        string listnNamenKlein = check[i].getName();
        transform(listnNamenKlein.begin(), listnNamenKlein.end(), 
        listnNamenKlein.begin(), :: tolower);
            if (listnNamenKlein == searchTerm) {
                cout << "\nKontakt gefunden!" << endl;
                check[i].showInfo();
                found = true;
            }
        }
    } 
    else if (searchOption == 2) {
       
        do {
            cout << "Gib die Telefonnummer ein: ";
            getline(cin, searchTerm);

            if (searchTerm.empty()) {
                cout << "Das Feld darf nicht leer sein!" << endl;
                continue;
            }

            inputValid = true;
            for (int i = 0; i < searchTerm.size(); i++) {
                if (!isdigit(searchTerm[i])) {
                    cout << "Die Nummer darf nur aus Zahlen bestehen!" << endl;
                    inputValid = false;
                    break;
                }
            }
        } while (!inputValid);

        for (int i = 0; i < check.size(); i++) {
            if (check[i].getPhoneNumber() == searchTerm) {
                cout << "\nKontakt gefunden!" << endl;
                check[i].showInfo();
                found = true;
            }
        }
    } 
    else {
        cout << "Falsche Option gewählt!" << endl;
        return;
    }
    if (!found) {
        cout << "Kein passender Eintrag gefunden." << endl;
    }
}

     void deleteContact(vector<Contact>& contactList) {
        string deleteName;
        bool foundContact = false;
        string confirm;

        if (contactList.empty()){
                cout << "Liste ist leer!" << endl;
                return;
            }

        do {

            cout << "Gib einen Namen ein, um den Kontakt komplett zu löschen!";
            getline(cin, deleteName);

            if(deleteName.empty()) {
            cout << "Das Feld darf nicht leer sein!" << endl;
        }
            
        } while(deleteName.empty()); 

        for (int j = 0; j < contactList.size(); j++) {
            if(contactList[j].getName() == deleteName) {
                foundContact = true;
                cout << "Der Name " << contactList[j].getName() << " wurde gefunden" << endl;
                contactList[j].showInfo();

                cout << "Möchtest du den Kontakt endgültig löschen? (Ja/Nein): " << endl; 
                getline(cin, confirm);
                transform(confirm.begin(), confirm.end(), confirm.begin(), ::tolower);
                

                if (confirm == "ja") {
                contactList.erase(contactList.begin() + j);
                cout << "Kontakt wurde erfolgreich gelöscht!" << endl;
                cout << "Übrige Kontakte: " << contactList.size() << endl;
                return;
                }
                else {
                    cout << "Abbruch! Kontakt wurde nicht gelöscht." << endl;
                    return;
                }
                }
        }
        if (!foundContact) {
                cout << "Name existiert nicht!" << endl;
            }
    }

void editContact(vector<Contact>& rewriteList) {

    string editName;
    string newName, newNumber, newMail;
    bool foundName = false;

    if (rewriteList.empty()) {
        cout << "Liste ist leer!" << endl;
        return;
    }

    bool inputName = true; 
    do {
        inputName = true;
        cout << "Gib einen Namen ein, um den Kontakt zu bearbeiten: ";
        getline(cin, editName);

        if (editName.empty()) {
            inputName = false;
            continue;
        }

        for (int i = 0; i < editName.size(); i++) {
            if (!isalpha(editName[i]) && !isspace(editName[i])) {
                cout << "Der Name darf nur aus Buchstaben bestehen!" << endl;
                inputName = false;
                break;
            }
        }
    } while (!inputName);

    for (int i = 0; i < rewriteList.size(); i++) {

        if (rewriteList[i].getName() == editName) {
            cout << "\nName wurde gefunden. Neue Daten eingeben: " << endl;
            foundName = true;
            bool dataValid = true;
            do {
                dataValid = true;
                cout << "Gib einen neuen Namen ein: ";
                getline(cin, newName);

                for (int s = 0; s < newName.size(); s++) {
                    if(!isalpha(newName[s]) && !isspace(newName[s])){
                        cout << "Fehler: Der Name darf nur aus Buchstaben bestehen! " << endl;
                        dataValid = false;
                        break;
                    }
                }
                if (!dataValid) {
                    continue;
                }
                
                cout << "Gib eine neue Telefonnummer ein: ";
                getline(cin, newNumber);
                

                for (int j = 0; j < newNumber.size(); j++) {
                    if (!isdigit(newNumber[j]) || newNumber.empty() || newNumber.size() < 5 ) {
                        cout << "Fehler: Die Nummer darf nur aus Zahlen bestehen!" << endl;
                        dataValid = false;
                        newNumber.clear();
                        continue;
                    }
                }
                    if (!dataValid) {
                    cout << "Fehler: Die Nummer ist zu kurz oder enthält falsche Zeichen!" << endl;
                    newNumber.clear(); 
                    dataValid = false;
                    continue;
                }
                
                cout << "Gib eine neue Email ein: ";
                getline(cin, newMail);

                
                if (!isValidEmail(newMail)) {
                cout << "Fehler: Das ist keine gültige E-Mail-Adresse!" << endl;
                dataValid = false;
                newMail.clear();
                continue;
        } 
            } while (!dataValid);

            rewriteList[i] = Contact(newName, newNumber, newMail);

            cout << "Kontakt wurde erfolgreich bearbeitet:" << endl;
            rewriteList[i].showInfo();
            return; 
        }
    } 
    if (!foundName) {
        cout << "Name existiert nicht in der Liste!" << endl;
    }
}

void saveToFile(vector<Contact>& folder) {

    ofstream file("contacts.txt");

    if(file.is_open()) {

        for(int i = 0; i < folder.size(); i++) {
            file << folder[i].getName() << endl;
            file << folder[i].getPhoneNumber() << endl;
            file << folder[i].getMail() << endl;  
        }
    
    file.close();
    cout << "Daten wurde gespeichert!" << endl;
 }
    else {
        cout << "Fehler: Datei konnte nicht gespeichert werden!" << endl;
    }
}

void loadFromFile(vector<Contact>& documents) {

    std::ifstream file("contacts.txt"); 
    
    string name, number, mail;

    if (file.is_open()) {
        
        while (getline(file, name)) { 
            
            if (getline(file, number) && getline(file, mail)) {
                documents.emplace_back(Contact(name, number, mail));
            }
        }
        
        file.close();
        cout << "Daten wurden erfolgreich geladen!" << endl;
    } 
    else {
        cout << "Keine Speicherdatei gefunden. Starte mit leerer Liste." << endl;
    }
}

void sortContact(vector<Contact> & category) {

    sort(category.begin(), category.end(), [] (const Contact & a, const Contact &b) {
        return a.getName() < b.getName();
    }); 

    cout << "Kontakte wurden alphabetisch sortiert! " << endl;
}
        
int main() {

    std::setlocale(LC_ALL, "de_DE.UTF-8");

    int option = 0;
    vector<Contact> contacts;
    loadFromFile(contacts);

    do {  

    cout << " **** Menü **** " << endl;
    cout << "1. Kontakt hinzufügen" << endl;
    cout << "2. Alle Kontakte anzeigen" << endl;
    cout << "3. Kontakt suchen" << endl;
    cout << "4. Kontakt löschen" << endl;
    cout << "5. Kontakt bearbeiten" << endl;
    cout << "6. Kontakte sortieren" << endl;
    cout << "7. Programm beenden" << endl;
    cout << "Auswahl: ";    
    
    if(!(cin >> option)) {
        cout << "Falsche Eingabe!" << endl;
        cin.clear();
        cin.ignore(1000, '\n');
        continue;
    }
    cin.ignore(1000, '\n');

    if(option == 1) {
       addContact(contacts);
    }
    else if (option == 2) {
        if (contacts.empty()) {
            cout << "Liste ist leer." << endl;
            continue;
        }
        else {
            for (int i = 0; i < contacts.size(); i++) {
            contacts[i].showInfo(); 
        }
        }
    }
    else if (option == 3) {

        if (contacts.empty()) {    
            cout << "Liste ist leer." << endl;
            continue;
        }
        else {
            searchContact(contacts);
        }   
    }
    else if (option == 4) {

         if (contacts.empty()) {
            cout << "Liste ist leer." << endl;
            continue;
        }
        deleteContact(contacts);
    }

    else if (option == 5) {
        if (contacts.empty()) {
            cout << "Liste ist leer." << endl;
            continue;
        }
        editContact(contacts);
    }

    else if (option == 6) {
        if (contacts.empty()) {
            cout << "Liste ist leer!" << endl;
            continue;
        }

        sortContact(contacts);
    }

    else if (option == 7) {
        saveToFile(contacts);
        cout << "Programm wurde erfolgreich beendet" << endl;
        break;
    }

    else {
        cout << "Falsche Eingabe!" << endl;
        cout << "Wähle eine option von 1 bis 7 " << endl;
        cin.clear();
        cin.ignore(1000, '\n');
        continue;;
    }
    } while(option != 7);

    return 0;
}