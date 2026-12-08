# TD1---Depinfo-Software-Engineering
Elements à recopier avant le test : 

package container;
import java.util.Arrays;
import java.util.Iterator;
import java.util.NoSuchElementException;

public class IntPriorityQueue <E extends Comparable<E>> implements Queue<E> {
    // on créé une classe publique dont les éléments sont de type inconnu mais
    //comparables, et IntPriorityQueue suit les exigences de Queue.java
    private int length; // exemple champs d'une classe
    private E[] tab ;

    //exemples de fonctions / lignes : 

    @Override
    public boolean insertElement(E value) {
    if (this.length == this.capacity) {
        this.tab = Arrays.copyOf(this.tab, this.capacity * 2);
        ...
    }
    ...
    while (pos > 0) {
        ...
        if (this.tab[pos].compareTo(this.tab[parent]) > 0) {
            E tmp = this.tab[pos];
            ...
        } else {
            break;
        }
    }
    ...
}

    @Override
    public E element() {
        if (this.isEmpty()){
            throw new NoSuchElementException();
        }
        ...
    }

    //exemple utilisation de compareTo (qui renvoie un entier) : 
    this.tab[child].compareTo( last)>0

    //exemple d'iterator : 

    @Override
    public Iterator<E> iterator() {
        // copie indépendante de la file
        final IntPriorityQueue<E> copy = new IntPriorityQueue<>(this.capacity);
        //les chevrons à droite disent déduis le type à partir de la variable de gauche
        copy.tab = Arrays.copyOf(this.tab, this.capacity);
        copy.length = this.length;
        //les champs de l'iterateur dès qu'on lance la boucle for

        return new Iterator<E>() {
            @Override
            public boolean hasNext() {
                return !copy.isEmpty();
                // si c'était pas copy, il faudrait faire IntPriorityQueue.this.tab.isEmpty()
            }

            @Override
            public E next() {
                if (!hasNext()) {
                    throw new NoSuchElementException();
                }
                return copy.popElement();
            }
        };
    }

}

//pour iterator : 

for (Type element : collection) {
    // utiliser element
}

exemple : 

int[] attendu = {5, 7, 9};
    int i = 0;
    for (int x : fifo) { // où fifo est la variable contenant la Intfifo de test
        assertEquals(attendu[i], x);
        i++;
    }


// pour les tests :


fonctionnalité d'IntelliJ  :
Ouvre IntFIFO.java, place le curseur sur le nom de la classe, puis Alt+Entrée (ou Ctrl+Shift+T / Cmd+Shift+T sur Mac) > Create Test.
Choisis JUnit 5, coche les méthodes à tester, valide.

Pour lancer les tests : clic sur la flèche verte à côté de la classe ou d'une méthode, ou en ligne de commande mvn test (Maven) ou gradle test (Gradle).

assertEquals, assertTrue, assertFalse, assertThrows,

petit tips : à rajouter dans le fichier pour simplifier le code des fonctions de test

@BeforeEach
void setUp() {
    fifo = new IntFIFO(10);
}

exemple de test : 

@Test
void popElement_surFileVide_leveException() {
    assertThrows(NoSuchElementException.class, () -> fifo.popElement());
}