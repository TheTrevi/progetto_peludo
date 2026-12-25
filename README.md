## Documentazione utile
* [Coordinate Systems - LearnOpenGL](https://learnopengl.com/Getting-started/Coordinate-Systems)

## TODO

### Grafica e Matematica
* *Nota:* attualmente siamo in vista ortogonale; per passare alla prospettiva vedere `Render3D::applyCameraProj`.
Dobbiamo fare questa funzione perché in vista ortografica, girando attorno alla funzione dato che in realtà è la funzione che gira
Se viene disegnato prima il davanti e poi il dietro rispetto alla telecamera, si vede il dietro e non ci piace. Mentre con 
la prospettiva questi calcoli vengono fatti automaticamente e si vede tutto giusto senza cambiare altro
* Modificare La funzione del colore, in questo momento fa un fià schifo
* Bug quando una funzione è sbagliata poi la libreria la perde cose, boh poi non riconosce più x,y come variabili
* Creare in `include/graph/` le seguenti classi:
  * `GradientDescent.h` — calcola il gradient descent e genera la mesh della traiettoria.
* Classe Log da buttare da qualche parte direi app, scriverla un po' carina e buttarla un po' in giro, sul pdf c'è scritto che gradient descend deve essere stampare uguale a come stampava al progetto intermedio
* Migliorare il sistema di errori, se l'erorre è troppo lungo deve andare a capo, magari un altro colore sarebbe carino e basta.
* Sarebbe da generare le linee del gradiente sulla funzione così si capisce meglio.

### Extra (se qualcuno ha voglia di perdere tempo)

**UI**
* Aggiungere animazione ai bottoni.
* Aggiungere la possibilità di scorrere negli `InputBox` con le frecce.
* Aggiungere animazione di comparsa della funzione.
* Modificare `TextRender` in modo che le cose non siano pixellate ma carine

**Stabilità / Eventi**
* Rimuovere i listener dagli eventi registrati (possibile crash in altri contesti, al momento non nel nostro caso).
