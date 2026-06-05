#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <csignal>
#include <unistd.h>

#define BAR_SIZE 20
double TH_CPU;
double TH_RAM;
double TH_DISK;

using namespace std;

volatile sig_atomic_t running = 1;


void notify(const string &title, const string &msg)
{
    string cmd = "notify-send \"" + title + "\" \"" + msg + "\"";
    system(cmd.c_str());
}

void cleanup(int sig)
{
    cout << "\nFermeture du programme...\n";

    remove("cpu.txt");
    remove("ram.txt");
    remove("disk.txt");

    running = 0;
}

double lire_fichier(const string &file)
{
    ifstream f(file);
    double v = 0;
    if (f.is_open())
        f >> v;
    return v;
}

void afficher_barre(const string &nom, double valeur)
{
    int nb = (int)(valeur * BAR_SIZE / 100.0);

    cout << nom << " [";

    for (int i = 0; i < BAR_SIZE; i++)
    {
        if (i < nb)
            cout << "*";
        else
            cout << " ";
    }

    cout << "] " << valeur << "%\n";
}

int main()
{
    signal(SIGINT, cleanup);

    cout << "=== Configuration des seuils ===\n";

    cout << "Seuil CPU (%) : ";
    cin >> TH_CPU;

    cout << "Seuil RAM (%) : ";
    cin >> TH_RAM;

    cout << "Seuil DISK (%) : ";
    cin >> TH_DISK;
    string cmd;

    while (running)
    {
        cmd = "top -bn1 | tail -n +8 | awk '{var += $9} END {print var}' > cpu.txt";
        system(cmd.c_str());
        double cpu = lire_fichier("cpu.txt");

        cmd = "top -bn1 | tail -n +8 | awk '{var += $10} END {print var}' > ram.txt";
        system(cmd.c_str());
        double ram = lire_fichier("ram.txt");

        cmd = "df -h | awk 'NR>1 {var += $5} END {print var}' > disk.txt";
        system(cmd.c_str());
        double disk = lire_fichier("disk.txt");

        system("clear");

        cout << "=== MONITEUR SYSTEME ===\n\n";

        afficher_barre("CPU", cpu);
        afficher_barre("RAM", ram);
        afficher_barre("DISK", disk);

        if (cpu > TH_CPU)
        notify("Alerte CPU",
            "CPU depasse " + to_string((int)TH_CPU) + "%");

        if (ram > TH_RAM)
            notify("Alerte RAM",
                "RAM depasse " + to_string((int)TH_RAM) + "%");

        if (disk > TH_DISK)
            notify("Alerte DISK",
                "DISK depasse " + to_string((int)TH_DISK) + "%");

        sleep(1);
    }

    return 0;
}  