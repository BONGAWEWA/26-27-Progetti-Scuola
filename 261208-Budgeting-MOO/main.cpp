#include <iostream>
#include <string>

using namespace std;

void menu();
void decidiAcquisto();
void decisioneNormale();
int chiediSiNo(const string &domanda);
int leggiScelta(int minimo, int massimo);

int main(){
    menu();

    return 0;
}

void menu(){
    int scelta;
    do{
        cout<<"\n=====Decisioni====="
            <<"\n1 - Decidere se comprare qualcosa"
            <<"\n2 - Decisioni normali"
            <<"\n0 - Esci"<<endl;

        scelta = leggiScelta(0, 2);
        if(scelta == -1){
            return;
        }

        switch(scelta){
            case 1:
            {
                decidiAcquisto();
                break;
            }
            case 2:
            {
                decisioneNormale();
                break;
            }
            case 0:
            {
                cout<<"\nArrivederci."<<endl;
                break;
            }
            default:
            {
                break;
            }
        }
    }while(scelta != 0);
}

void decidiAcquisto(){
    int risposta = chiediSiNo("Ti piace?");
    if(risposta == -1){
        return;
    }
    if(risposta == 2){
        cout<<"\nNon comprare."<<endl;
        return;
    }

    risposta = chiediSiNo("Ti serve?");
    if(risposta == -1){
        return;
    }
    if(risposta == 2){
        cout<<"\nNon comprare."<<endl;
        return;
    }

    risposta = chiediSiNo("Ne vale la pena?");
    if(risposta == -1){
        return;
    }
    if(risposta == 2){
        cout<<"\nNon comprare."<<endl;
        return;
    }

    risposta = chiediSiNo("Hai altre possibilita' di comprare questa cosa?");
    if(risposta == -1){
        return;
    }
    if(risposta == 2){
        cout<<"\nCompra."<<endl;
        return;
    }

    risposta = chiediSiNo("Costa molto?");
    if(risposta == -1){
        return;
    }
    if(risposta == 2){
        cout<<"\nCompra."<<endl;
        return;
    }

    risposta = chiediSiNo("Hai ancora soldi?");
    if(risposta == -1){
        return;
    }
    if(risposta == 1){
        cout<<"\nCompra."<<endl;
    }else{
        cout<<"\nNon comprare."<<endl;
    }
}

void decisioneNormale(){
    int risposta = chiediSiNo("Ne vale la pena?");
    if(risposta == -1){
        return;
    }
    if(risposta == 2){
        cout<<"\nNon farlo."<<endl;
        return;
    }

    cout<<"\nPensi di pentirtene piu' avanti?"
        <<"\n1 - Forse"
        <<"\n2 - Probabilmente no"<<endl;
    risposta = leggiScelta(1, 2);
    if(risposta == -1){
        return;
    }
    if(risposta == 1){
        cout<<"\nNon farlo."<<endl;
    }else{
        cout<<"\nFallo."<<endl;
    }
}

int chiediSiNo(const string &domanda){
    cout<<"\n"<<domanda
        <<"\n1 - Si"
        <<"\n2 - No"<<endl;
    return leggiScelta(1, 2);
}

int leggiScelta(int minimo, int massimo){
    int scelta;
    while(true){
        cout<<"> ";
        if(cin>>scelta){
            if((scelta >= minimo) && (scelta <= massimo)){
                cin.ignore(10000, '\n');
                return scelta;
            }
        }else if(cin.eof()){
            return -1;
        }

        cout<<"\nInput non valido. Ritenta."<<endl;
        cin.clear();
        cin.ignore(10000, '\n');
    }
}