#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>

#define BAR_SIZE 20

double TH_CPU;
double TH_RAM;
double TH_DISK;

volatile sig_atomic_t running = 1;

void notify(const char *title, const char *msg)
{
    char cmd[256];
    snprintf(cmd, sizeof(cmd), "notify-send \"%s\" \"%s\"", title, msg);
    system(cmd);
}

void cleanup(int sig)
{
    printf("\nFermeture du programme...\n");
    remove("cpu.txt");
    remove("ram.txt");
    remove("disk.txt");
    running = 0;
}

double lire_fichier(const char *file)
{
    FILE *f = fopen(file, "r");
    double v = 0;

    if (f)
    {
        fscanf(f, "%lf", &v);
        fclose(f);
    }

    return v;
}

void afficher_barre(const char *nom, double valeur)
{
    int nb = (int)(valeur * BAR_SIZE / 100.0);

    printf("%s [", nom);

    for (int i = 0; i < BAR_SIZE; i++)
    {
        if (i < nb)
            printf("*");
        else
            printf(" ");
    }

    printf("] %.1f%%\n", valeur);
}

int main()
{
    signal(SIGINT, cleanup);

    printf("=== Configuration des seuils ===\n");

    printf("Seuil CPU (%%) : ");
    scanf("%lf", &TH_CPU);

    printf("Seuil RAM (%%) : ");
    scanf("%lf", &TH_RAM);

    printf("Seuil DISK (%%) : ");
    scanf("%lf", &TH_DISK);

    char cmd[256];

    while (running)
    {
        /* CPU*/
        snprintf(cmd, sizeof(cmd),
                 "top -bn1 | tail -n +8 | awk '{var += $9} END {print var}' > cpu.txt");
        system(cmd);
        double cpu = lire_fichier("cpu.txt");

        /* RAM */
        snprintf(cmd, sizeof(cmd),
                 "top -bn1 | tail -n +8 | awk '{var += $10} END {print var}' > ram.txt");
        system(cmd);
        double ram = lire_fichier("ram.txt");

        /* DISK*/
        snprintf(cmd, sizeof(cmd),
                 "df -h | awk 'NR>1 {var += $5} END {print var}' > disk.txt");
        system(cmd);
        double disk = lire_fichier("disk.txt");

        system("clear");

        printf("=== MONITEUR SYSTEME ===\n\n");

        afficher_barre("CPU", cpu);
        afficher_barre("RAM", ram);
        afficher_barre("DISK", disk);

        if (cpu > TH_CPU)
        {
            char msg[128];
            snprintf(msg, sizeof(msg),"CPU depasse %.1f%%", TH_CPU);
            notify("Alerte CPU", msg);
        }

        if (ram > TH_RAM)
        {
            char msg[128];
            snprintf(msg, sizeof(msg),"RAM depasse %.1f%%", TH_RAM);
            notify("Alerte RAM", msg);
        }

        if (disk > TH_DISK)
        {
            char msg[128];
            snprintf(msg, sizeof(msg),"DISK depasse %.1f%%", TH_DISK);
            notify("Alerte DISK", msg);
        }

        sleep(1);
    }

    return 0;
}