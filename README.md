## Documentazione utile
* [Coordinate Systems - LearnOpenGL](https://learnopengl.com/Getting-started/Coordinate-Systems)

## TODO

### Grafica e Matematica
* *Nota:* attualmente siamo in vista ortogonale; per passare alla prospettiva vedere `Render3D::applyCameraProj`.
* Modificare La funzione del colore, in questo momento fa un fià schifo
* Creare in `include/graph/` le seguenti classi:
  * `GradientDescent.h` — calcola il gradient descent e genera la mesh della traiettoria.
* Classe Log da buttare da qualche parte direi app, scriverla un po' carina e buttarla un po' in giro, sul pdf c'è scritto che gradient descend deve essere stampare uguale a come stampava al progetto intermedio
* Migliorare il sistema di errori, se l'erorre è troppo lungo deve andare a capo, magari un altro colore sarebbe carino e basta.
* Sarebbe da generare le linee del gradiente sulla funzione così si capisce meglio.
* Problema quando i punti della funzione sono tanto grandi / vanno verso infinito, perché è massa brutta il disegno vedi "1/(x+y)"
* Passare in qualche modo i valori del dominio alla grid 
* Disegnare le frecce invece che le linee per gli assi

## Migliorie
* Invece di passare i vertici dei triangoli uno ad uno ogni ciclo di disegno, si può creare un vertexBuffer e un IndexBuffer dentro la CPU e passarli
Solo quando cambia funzione, in modo che poi è super fast, poi possiamo anche linkare una fragment Shader e gli diamo tutti i colori che vogliamo.

### Extra (se qualcuno ha voglia di perdere tempo)

**UI**
* Aggiungere animazione ai bottoni.
* Aggiungere la possibilità di scorrere negli `InputBox` con le frecce.
* Aggiungere animazione di comparsa della funzione.
* Modificare `TextRender` in modo che le cose non siano pixellate ma carine

**Stabilità / Eventi**
* Rimuovere i listener dagli eventi registrati (possibile crash in altri contesti, al momento non nel nostro caso).
