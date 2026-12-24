## Documentazione utile
* [Coordinate Systems - LearnOpenGL](https://learnopengl.com/Getting-started/Coordinate-Systems)

## TODO

### Grafica e Matematica
* Aggiungere in `Render3D` una funzione per disegnare la superficie.
  * *Nota:* attualmente siamo in vista ortogonale; per passare alla prospettiva vedere `Render3D::applyCameraProj`.
* Creare in `include/graph/` le seguenti classi:
  * `Mesh.h` — contiene i punti/vertici da passare a `Render3D`.
  * `SurfaceSampler.h` — calcola la mesh della funzione $f(x, y)$.
  * `GradientDescent.h` — calcola il gradient descent e genera la mesh della traiettoria.
* Classe Log da buttare da qualche parte direi app, scriverla un po' carina e buttarla un po' in giro, sul pdf c'è scritto che gradient descend deve essere stampare uguale a come stampava al progetto intermedio
* Scrivere un sistema di errori, lo stato della sidebar viene già stampato in basso a sinistra, sarebba da scrivere gli output del provare a fare il parse della funione, così se c'è un errore lo scrive.

### Extra (se qualcuno ha voglia di perdere tempo)

**UI**
* Aggiungere animazione ai bottoni.
* Aggiungere la possibilità di scorrere negli `InputBox` con le frecce.
* Aggiungere animazione di comparsa della funzione.
* Modificare `TextRender` in modo che le cose non siano pixellate ma carine

**Stabilità / Eventi**
* Rimuovere i listener dagli eventi registrati (possibile crash in altri contesti, al momento non nel nostro caso).
