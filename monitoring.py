import psutil
import tkinter as tk
from tkinter import ttk
from matplotlib.backends.backend_tkagg import FigureCanvasTkAgg
from matplotlib.figure import Figure
from collections import deque
from plyer import notification

MAX_POINTS = 60
INTERVAL_MS = 1000

cpu_alerte = False
ram_alerte = False
disk_alerte = False

paused = False

cpu_hist = deque([0] * MAX_POINTS, maxlen=MAX_POINTS)
mem_hist = deque([0] * MAX_POINTS, maxlen=MAX_POINTS)
disk_hist = deque([0] * MAX_POINTS, maxlen=MAX_POINTS)

root = tk.Tk()
root.title("Moniteur Système")
root.geometry("1000x700")

#seuls de dépassement
CPU_SEUIL = tk.DoubleVar(value=80)
RAM_SEUIL = tk.DoubleVar(value=80)
DISK_SEUIL = tk.DoubleVar(value=90)

stats = tk.StringVar()

label = ttk.Label(root, textvariable=stats, font=("Segoe UI", 12))
label.pack(pady=8)

seuil_frame = ttk.Frame(root)
seuil_frame.pack(pady=5)

ttk.Label(seuil_frame, text="CPU (%)").grid(row=0, column=0, padx=5)
ttk.Entry(seuil_frame, textvariable=CPU_SEUIL, width=8).grid(row=0, column=1)

ttk.Label(seuil_frame, text="RAM (%)").grid(row=0, column=2, padx=5)
ttk.Entry(seuil_frame, textvariable=RAM_SEUIL, width=8).grid(row=0, column=3)

ttk.Label(seuil_frame, text="Disque (%)").grid(row=0, column=4, padx=5)
ttk.Entry(seuil_frame, textvariable=DISK_SEUIL, width=8).grid(row=0, column=5)

# graphe 
fig = Figure(figsize=(10, 5), dpi=100)
ax = fig.add_subplot(111)

canvas = FigureCanvasTkAgg(fig, master=root)
canvas.get_tk_widget().pack(fill="both", expand=True)

btn_frame = ttk.Frame(root)
btn_frame.pack(pady=6)

def envoyer_notification(titre, message):
    notification.notify(title=titre, message=message, timeout=5)

def toggle_pause():
    global paused
    paused = not paused
    pause_btn.config(text="Reprendre" if paused else "Pause")

pause_btn = ttk.Button(btn_frame, text="Pause", command=toggle_pause)
pause_btn.pack(side="left", padx=5)

# mise à jours
def update():
    global cpu_alerte, ram_alerte, disk_alerte

    if not paused:

        cpu = psutil.cpu_percent(interval=None)
        mem = psutil.virtual_memory().percent
        disk = psutil.disk_usage("/").percent

        #sauvegarde seuil
        try:
            cpu_seuil = float(CPU_SEUIL.get())
            ram_seuil = float(RAM_SEUIL.get())
            disk_seuil = float(DISK_SEUIL.get())
        except:
            cpu_seuil = 80
            ram_seuil = 80
            disk_seuil = 90

        # envoie alerte
        if cpu >= cpu_seuil:
            if not cpu_alerte:
                envoyer_notification(
                    "Alerte CPU",
                    f"CPU élevé : {cpu:.1f}% (seuil {cpu_seuil:.0f}%)"
                )
                cpu_alerte = True
        else:
            cpu_alerte = False

        if mem >= ram_seuil:
            if not ram_alerte:
                envoyer_notification(
                    "Alerte RAM",
                    f"RAM élevée : {mem:.1f}% (seuil {ram_seuil:.0f}%)"
                )
                ram_alerte = True
        else:
            ram_alerte = False

        if disk >= disk_seuil:
            if not disk_alerte:
                envoyer_notification(
                    "Alerte DISK",
                    f"Disque élevé : {disk:.1f}% (seuil {disk_seuil:.0f}%)"
                )
                disk_alerte = True
        else:
            disk_alerte = False

        # historique du pause
        cpu_hist.append(cpu)
        mem_hist.append(mem)
        disk_hist.append(disk)

        stats.set(
            f"CPU: {cpu:.1f}% (S:{cpu_seuil:.0f}%)   "
            f"RAM: {mem:.1f}% (S:{ram_seuil:.0f}%)   "
            f"Disque: {disk:.1f}% (S:{disk_seuil:.0f}%)"
        )

        ax.clear()
        ax.plot(list(cpu_hist), label="CPU %")
        ax.plot(list(mem_hist), label="RAM %")
        ax.plot(list(disk_hist), label="Disque %")

        ax.set_ylim(0, 100)
        ax.set_title("Utilisation système temps réel")
        ax.set_ylabel("Pourcentage (%)")
        ax.set_xlabel("Temps")

        ax.legend(loc="upper left")
        ax.grid(True, alpha=0.3)

        canvas.draw()

    root.after(INTERVAL_MS, update)

update()
root.mainloop()