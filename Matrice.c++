#include <iostream>
#include <string>
using namespace std;

#define P 8
#define N 3
#define M 4

// Structures
struct Client {
    int idcl;
    string nom;
    string prénom;
    string filière;
    string niveau;
};

struct Facture {
    int idfact;
    int montant;
    string objet;
    int idcl;
};

// Fonction pour remplir les clients
void remplir_client(Client clients[P]) {
    for (int i = 0; i < P; i++) {
        cout << "\nClient " << i+1 << "\n";

        cout << "Entrez l'ID du client : ";
        cin >> clients[i].idcl;
        cin.ignore(); // vider le buffer

        cout << "Entrez le nom : ";
        getline(cin, clients[i].nom);

        cout << "Entrez le prénom : ";
        getline(cin, clients[i].prenom);

        cout << "Entrez la filière : ";
        getline(cin, clients[i].filiere);

        cout << "Entrez le niveau : ";
        getline(cin, clients[i].niveau);
    }
}

// Fonction pour remplir les factures
void remplir_fact(Facture mat[N][M]) {
    string objets_valides[] = {"inscription", "tenue", "mensualite"};

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            cout << "\nFacture [" << i << "][" << j << "]\n";

            cout << "Entrez l'ID de la facture : ";
            cin >> mat[i][j].idfact;

            cout << "Entrez le montant : ";
            cin >> mat[i][j].montant;

            cout << "Entrez l'ID du client : ";
            cin >> mat[i][j].idcl;

            cin.ignore(); // vider le buffer avant getline

            // Objet avec contrôle
            string obj;
            bool valide = false;
            do {
                cout << "Entrez l'objet (inscription / tenue / mensualite) : ";
                getline(cin, obj);
                valide = false;
                for (int k = 0; k < 3; k++) {
                if (obj == objets_valides[k]) {
                valide = true;
                break;
        }
    }

    if (!valide)
        cout << "Objet invalide ! Réessayez.\n";
                
           

    valide = false;
   
            } while (!valide);

            mat[i][j].objet = obj;
        }
    }
}
// Nombre de clients inscritent
int compter_clients_inscription(Client clients[P], Facture mat[N][M]) {
    bool deja_compte[P] = {false};  // tableau pour ne pas compter deux fois le même client
    int total = 0;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (mat[i][j].objet == "inscription") {
                // chercher l'index du client correspondant
                for (int k = 0; k < P; k++) {
                    if (clients[k].idcl == mat[i][j].idcl && !deja_compte[k]) {
                        total++;
                        deja_compte[k] = true; // marquer comme compté
                        break;
                    }
                }
            }
        }
    }

    return total;
}

// Calcul pour le montant total des inscription
int total_inscriptions(Facture mat[N][M]) {
    int total = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (mat[i][j].objet == "inscription") {
                total += mat[i][j].montant;
            }
        }
    }
    return total;
}

// Calcul pour le montant total des inscription par filiere
void total_inscription_par_filiere(Client clients[P], Facture mat[N][M]) {
    int total_IR = 0;
    int total_MAI = 0;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (mat[i][j].objet == "inscription") {
                // chercher le client correspondant
                for (int k = 0; k < P; k++) {
                    if (clients[k].idcl == mat[i][j].idcl) {
                        if (clients[k].filiere == "IR")
                            total_IR += mat[i][j].montant;
                        else if (clients[k].filiere == "MAI")
                            total_MAI += mat[i][j].montant;
                        break;
                    }
                }
            }
        }
    }

    cout << "\nTotal inscriptions par filière :\n";
    cout << "IR  : " << total_IR << " FCFA\n";
    cout << "MAI : " << total_MAI << " FCFA\n";
}

// Moyenne pour les montants par rapport a la mensualité
double moyenne_mensualite(Facture mat[N][M]) {
    int total = 0;
    int nb = 0;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (mat[i][j].objet == "mensualité") {
                total += mat[i][j].montant;
                nb++;
            }
        }
    }

    if (nb == 0) return 0.0; // éviter division par zéro
    return static_cast<double>(total) / nb;
}

// calcul pour le total des payement par rapport a l'idcl
void total_par_client(Client clients[P], Facture mat[N][M]) {
    for (int k = 0; k < P; k++) {
        int total = 0;
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < M; j++) {
                if (mat[i][j].idcl == clients[k].idcl) {
                    total += mat[i][j].montant;
                }
            }
        }
        cout << "Client " << clients[k].nom << " " << clients[k].prenom
             << " (ID=" << clients[k].idcl << ") a payé un total de : "
             << total << " FCFA\n";
    }
}

// calcul pour le total paiement par niveau
void total_par_niveau(Client clients[P], Facture mat[N][M]) {
    int total_M1 = 0;
    int total_M2 = 0;

    for (int k = 0; k < P; k++) {
        // parcourir toutes les factures
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < M; j++) {
                if (mat[i][j].idcl == clients[k].idcl) {
                    if (clients[k].niveau == "M1")
                        total_M1 += mat[i][j].montant;
                    else if (clients[k].niveau == "M2")
                        total_M2 += mat[i][j].montant;
                }
            }
        }
    }

    cout << "\nTotal payé par niveau :\n";
    cout << "M1 : " << total_M1 << " FCFA\n";
    cout << "M2 : " << total_M2 << " FCFA\n";
}

// Le liste des paiement par rapport au nom de l'etudiant
void liste_paiements_par_etudiant(Client clients[P], Facture mat[N][M]) {
    for (int k = 0; k < P; k++) {
        cout << "\nEtudiant : " << clients[k].nom << " " << clients[k].prenom 
             << " (ID=" << clients[k].idcl << ")\n";
        cout << "---------------------------------\n";
        bool a_facture = false;

        for (int i = 0; i < N; i++) {
            for (int j = 0; j < M; j++) {
                if (mat[i][j].idcl == clients[k].idcl) {
                    cout << "Facture ID=" << mat[i][j].idfact 
                         << ", Objet=" << mat[i][j].objet 
                         << ", Montant=" << mat[i][j].montant << " FCFA\n";
                    a_facture = true;
                }
            }
        }

        if (!a_facture) {
            cout << "Aucune facture enregistrée.\n";
        }
    }
}

// le montant maximum de payement
void montant_max_par_objet(Facture mat[N][M]) {
    int max_inscription = 0;
    int max_tenue = 0;
    int max_mensualite = 0;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (mat[i][j].objet == "inscription" && mat[i][j].montant > max_inscription)
                max_inscription = mat[i][j].montant;
            else if (mat[i][j].objet == "tenue" && mat[i][j].montant > max_tenue)
                max_tenue = mat[i][j].montant;
            else if (mat[i][j].objet == "mensualité" && mat[i][j].montant > max_mensualite)
                max_mensualite = mat[i][j].montant;
        }
    }

    cout << "\nMontant maximum par objet :\n";
    cout << "Inscription : " << max_inscription << " FCFA\n";
    cout << "Tenue       : " << max_tenue << " FCFA\n";
    cout << "Mensualité  : " << max_mensualite << " FCFA\n";
}
// Afficher la liste des versement par rapport a l'idcl
void liste_versements_par_id(Client clients[P], Facture mat[N][M]) {
    for (int k = 0; k < P; k++) {
        cout << "\nClient ID=" << clients[k].idcl 
             << " - " << clients[k].nom << " " << clients[k].prenom << "\n";
        cout << "---------------------------------\n";
        bool a_versement = false;

        for (int i = 0; i < N; i++) {
            for (int j = 0; j < M; j++) {
                if (mat[i][j].idcl == clients[k].idcl) {
                    cout << "Facture ID=" << mat[i][j].idfact 
                         << ", Objet=" << mat[i][j].objet 
                         << ", Montant=" << mat[i][j].montant << " FCFA\n";
                    a_versement = true;
                }
            }
        }

        if (!a_versement) {
            cout << "Aucun versement enregistré.\n";
        }
    }
}

// Trier le tableau client par rapport au nom
void trier_clients_par_nom(Client clients[P]) {
    for (int i = 0; i < P-1; i++) {
        for (int j = i+1; j < P; j++) {
            if (clients[i].nom > clients[j].nom) {
                // échanger
                Client temp = clients[i];
                clients[i] = clients[j];
                clients[j] = temp;
            }
        }
    }
}

// Trier le tableau facture par rapport au montant
void trier_factures_par_montant(Facture mat[N][M]) {
    Facture temp[N*M];
    int index = 0;

    // Copier toutes les factures dans un tableau temporaire
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            temp[index++] = mat[i][j];
        }
    }

    // Tri simple par bulle sur le tableau temporaire
    for (int i = 0; i < N*M - 1; i++) {
        for (int j = i + 1; j < N*M; j++) {
            if (temp[i].montant > temp[j].montant) {
                Facture t = temp[i];
                temp[i] = temp[j];
                temp[j] = t;
            }
        }
    }

    // Réinjecter dans la matrice
    index = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            mat[i][j] = temp[index++];
        }
    }
}

// Fonction pour afficher les facture
void afficher_fact(Facture mat[N][M]) {
    cout << "\n--- Toutes les factures ---\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            cout << "Facture [" << i << "][" << j << "] : "
                 << "ID=" << mat[i][j].idfact
                 << ", Montant=" << mat[i][j].montant
                 << ", Objet=" << mat[i][j].objet
                 << ", ID Client=" << mat[i][j].idcl << endl;
        }
    }
}

// Fonctions pour afficher les clients
void afficher_client(Client clients[P]) {
    cout << "\n--- Tous les clients ---\n";
    for (int i = 0; i < P; i++) {
        cout << "Client " << i+1 << " : ID=" << clients[i].idcl
             << ", Nom=" << clients[i].nom
             << ", Prénom=" << clients[i].prenom
             << ", Filière=" << clients[i].filiere
             << ", Niveau=" << clients[i].niveau << endl;
    }
}
// Programme principal
int main() {
	Client clients[P];
    Facture mat[N][M];

    cout << "=== Remplissage des clients ===\n";
    remplir_client(clients);

    cout << "\n=== Remplissage des factures ===\n";
    remplir_fact(mat);

    afficher_client(clients);
    afficher_fact(mat);
    
    int nb_clients_inscrits = compter_clients_inscription(clients, mat);
    cout << "\nNombre de clients inscrits : " << nb_clients_inscrits << endl;
    nb_clients_inscrits = compter_clients_inscription(clients, mat);
    
 	int total_inscrits = total_inscriptions(mat);

	cout << "\nNombre de clients inscrits : " << nb_clients_inscrits << endl;
	cout << "Montant total des inscriptions : " << total_inscrits << " FCFA" << endl;
	
	total_inscription_par_filiere(clients, mat);
	
	double moyenne = moyenne_mensualite(mat);
	cout << "\nMoyenne des montants pour les mensualités : " << moyenne << " FCFA\n";
	
	total_par_client(clients, mat);
	
	total_par_niveau(clients, mat);
	
	liste_paiements_par_etudiant(clients, mat);
	
	montant_max_par_objet(mat);
	
	liste_versements_par_id(clients, mat);
	
	trier_clients_par_nom(clients);

	trier_factures_par_montant(mat);











    return 0;
}