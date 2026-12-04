#include <string>
#include "file.h"

/*namespace {
    int leggiInteroInRange(const string &prompt, int minimo, int massimo) {
        int valore;
        cout << prompt;
        while (!(cin >> valore) || valore < minimo || valore > massimo) {
            cout << "\nInput non valido. Inserisci un numero tra "
                 << minimo << " e " << massimo << "\n> ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return valore;
    }
}*/
//^Questo blocco di codice mi è stato dato da un IA, ne capisco la logica, l'unica cosa che non capisco è la semantica nell'argomento in cin.ignore(), quindi ho deciso di non usare questo blocco di codice


void menu(string &frase, string &fraseCifrata){
    int scelta;
    do{
        cout<<"\n=====Cifrario di Cesare====="
            <<"\n1 - Cifra un testo"
            <<"\n2 - Decifra un testo"
            <<"\n0 - Esci"<<endl;
        
        while(!(cin>>scelta) || (scelta < 0) || (scelta > 2)){      //al posto di questo while potevo usare "scelta = leggiInteroInRange("\n> ", 0, 2);" ma richiede l'uso del blocco di codice in namespace
                cout<<"\nInput non valido."
                    <<"\nRitenta: ";
                cin.clear();
                cin.ignore(10000, '\n');
        }
        cin.ignore(10000, '\n'); //pulisce caratteri oltre alla scelta dopo un '\n'(enter di un utente) cin>>scelta

        switch(scelta){
            case 1:
            {
                fraseCifrata = cifraTesto();
                //frase.clear();          cancella la frase iniziale da memoria per offuscare/eliminare la frase iniziale(non cifrata)
                break;
            }
            case 2:
            {
                frase = decifraTesto(fraseCifrata);             //decifra la frase cifrata precedentemente(magari implementare stessa cosa con case 1, ovvero se una frase è gia stata cifrata chiedere se si vuole ricifrare la frase cifrata precedentemente)
                fraseCifrata.clear();       //presuppone che fraseCifrata non venga piu utilizzato siccome la frase è stata decifrata, quindi la cancella permettendoci di decifrare una frase che l'utente possiede già
                //decifraTesto(); se utente vuole decifrare una frase nuova senza avere la necessita di dover cifrare una frase(overloading?)
                break;
            }
            case 0:
            {
                cout<<"\nArrivederci."<<endl;   
            }
            default:
            {
                break;
            }
        }
    }while(scelta != 0);
}

string cifraTesto(){
    string temp;
    int chiave;
    
    cout<<"\nInserisci la frase da cifrare."
        <<"\n>";
    getline(cin, temp);           //legge anche gli spazi iniziali come '    ciao' anche se gli spazi non vengono cifrati
    
    cout<<"\nInserisci la chiave di cifratura.(1-25)"
        <<"\n>";
    while(!(cin>>chiave) || (chiave < 1) || (chiave > 25)){     //cambiato intervallo valido da 1 a 25 invece di 0 a 25 per evitare di non cifrare una frase
        cout<<"\nInput non valido. Ritenta."
            <<"\n>";
        cin.clear();
        cin.ignore(10000, '\n');
    }    
    cin.ignore(10000, '\n');

    for (char &c : temp) {          //ho chiesto aiuto per questo blocco di codice fondamentale 'for' a un IA (non capisco static_cast<char>, so solo che riconverte in char dopo aver fatto operazioni con i caratteri convertiti in int(ASCII))
        if (c >= 'A' && c <= 'Z'){
            c = static_cast<char>('A' + (c - 'A' + chiave) % 26);
        }
    }
    cout<<"\nFrase cifrata: "<<temp<<endl;
    return temp;
}

string decifraTesto(string fraseCifrata) {
    string temp = fraseCifrata;
    int chiave;

    if(temp.empty()){           //esegue questo if solo se non è stata cifrata precedentemente una frase(vorrei implementare la possibilita che l'utente possa scegliere se voglia decifrare una frase che possiede gia anche senza dover prima cifrare una frase)
        cout<<"\nInserisci la frase da decifrare."
            <<"\n>";
        getline(cin, temp);
    }else{
        cout<<"\nDecodifico l'ultima frase cifrata: \""<<temp<<"\"";
    }

    cout<<"\nInserisci la chiave di decifratura (1-25)."
        <<"\n>";
    while (!(cin >> chiave) || (chiave < 1) || (chiave > 25)) {
        cout<<"\nInput non valido. Ritenta."
            <<"\n>";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    cin.ignore(10000, '\n');

    for(char &c : temp){            //ho chiesto aiuto per questo blocco di codice fondamentale 'for' a un IA (non capisco static_cast<char>, so solo che riconverte in char dopo aver fatto operazioni con i caratteri convertiti in int(ASCII))
        if(c >= 'A' && c <= 'Z'){
            c = static_cast<char>('A' + (c - 'A' - chiave + 26) % 26);
        }
    }

    cout<<"\nFrase decifrata: "<<temp<<endl;
    return temp;
}