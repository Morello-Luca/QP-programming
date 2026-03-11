import matplotlib.pyplot as plt
import numpy as np

# Caricamento dati dal file generato dal C++
try:
    data = np.loadtxt('dati_test_qp.txt')
except Exception as e:
    print(f"Errore: Assicurati di aver eseguito il codice C++ prima. {e}")
    exit()

tempo = data[:, 0]
soluzione = data[:, 1]
limite_u = data[:, 2]

# Creazione del grafico
plt.figure(figsize=(10, 6))

# Plot della soluzione ottima
plt.plot(tempo, soluzione, label='Soluzione Ottima $x^*$ (QP)', color='#1f77b4', linewidth=2.5)

# Plot del limite (Muro Virtuale)
plt.axhline(y=2.0, color='#d62728', linestyle='--', label='Vincolo Superiore $u=2.0$', linewidth=2)

# Riempimento area non ammissibile (opzionale, molto professionale)
plt.fill_between(tempo, 2.0, 2.5, color='#d62728', alpha=0.1, label='Regione Non Ammissibile')

# Personalizzazione estetica
plt.title('Validazione del Vincolo: Test del Muro Virtuale', fontsize=15, fontweight='bold')
plt.xlabel('Tempo [s]', fontsize=12)
plt.ylabel('Valore Variabile di Controllo', fontsize=12)
plt.grid(True, which='both', linestyle='--', alpha=0.5)
plt.legend(loc='lower right', frameon=True, shadow=True)

# Impostazione limiti assi per chiarezza
plt.ylim(0, 2.5)
plt.xlim(0, max(tempo))

# Salvataggio in alta risoluzione per il report (PNG o PDF per LaTeX)
plt.savefig('grafico_validazione_qp.png', dpi=300, bbox_inches='tight')
print("Grafico 'grafico_validazione_qp.png' creato con successo!")
plt.show()