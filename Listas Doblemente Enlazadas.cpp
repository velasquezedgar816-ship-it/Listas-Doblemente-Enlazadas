#include<iostream>
using namespace std;

struct NodoDoble {
	int datos;                              // El valor que vamos a guardar
	NodoDoble* siguiente;                   // Puntero al vecino de adelante
	NodoDoble* anterior;                    // Puntero al vecino de atrás
};				

class ListaDoble {
private:
	NodoDoble* cabeza;                      // El puntero que siempre marca el inicio
public:
	ListaDoble() : cabeza(NULL) {}          // Al empezar, la lista está vacía

	void insertarInicio(int valor) {
		NodoDoble* nuevo = new NodoDoble;   // Pido memoria para el nuevo integrante
		nuevo->datos = valor;               // Le asigno su valor
		nuevo->siguiente = cabeza;          // El nuevo apunta al que antes era el primero
		nuevo->anterior = NULL;             // Como va al inicio, atrás no tiene a nadie

		if (cabeza != NULL) {               // Si la lista ya tenía gente...
			cabeza->anterior = nuevo;       // El viejo primero ahora apunta atrás al nuevo
		}

		cabeza = nuevo;                     // La cabeza ahora oficialmente es el nuevo nodo
	}

	void imprimirAdelante() {
		NodoDoble* actual = cabeza;         // Empiezo desde la cabeza
		cout << "lista(adelante):";
		while (actual != NULL) {            // Mientras no llegue al final de la cadena...
			cout << actual->datos << " <->"; // Imprimo el dato con flechas dobles
			actual = actual->siguiente;     // Me paso al siguiente eslabón
		}
		cout << endl;
	}

	void imprimirAtras() {
		NodoDoble* actual = cabeza;
		if (actual == NULL) return;         // Si está vacía, no hago nada
		
		while (actual->siguiente != nullptr) { // Primero viajo hasta el puro final
			actual = actual->siguiente;
		}
		
		cout << "lista(atras):";
		while (actual != nullptr) {         // Ya en el final, camino hacia atrás
			cout << actual->datos << " <->";
			actual = actual->anterior;      // Uso el puntero 'anterior' para retroceder
		}
		cout << "NULL" << endl;
	}

	void eliminar(int valor) {
		NodoDoble* actual = cabeza;         // Empiezo buscando desde el principio
		while (actual != nullptr && actual->datos != valor) {
			actual = actual->siguiente;     // Avanzo hasta encontrar el número
		}
		if (actual == nullptr) {            // Si llegué al final y no lo vi...
			cout << "valor no encontrado." << endl;
			return;
		}

		if (actual->anterior != nullptr) {  // Si el que borro no es el primero
			actual->anterior->siguiente = actual->siguiente; // El de atrás se salta al de adelante
		}
		else {
			cabeza = actual->siguiente;     // Si era el primero, el segundo ahora es cabeza
		}

		if (actual->siguiente != nullptr) { // Si el que borro no es el último
			actual->siguiente->anterior = actual->anterior; // El de adelante se conecta con el de atrás
		}
		delete actual;                      // Borro el nodo de la memoria (limpieza)
		cout << "Valor eliminado:" << valor << endl;
	}

	~ListaDoble() {                         // Destructor para borrar toda la lista al final
		NodoDoble* actual = cabeza;
		while (actual != nullptr) {
			NodoDoble* siguinte = actual->siguiente;
			delete actual;                  // Borro el nodo actual
			actual = siguinte;              // Me paso al que sigue antes de perderlo
		}
	}
};

int main() {
	ListaDoble lista;                       // Creamos nuestra lista doble
	lista.insertarInicio(20);               // Meto el 20
	lista.insertarInicio(30);               // Meto el 30 adelante del 20
	lista.insertarInicio(40);               // Meto el 40 hasta el frente
	
	cout << "lista doblemente encadenada:" << endl;
	lista.imprimirAdelante();               // Salida: 40 <-> 30 <-> 20
	lista.imprimirAtras();                  // Salida: 20 <-> 30 <-> 40

	lista.eliminar(30);                     // Quitamos el de en medio
	cout << "Despues de eliminar 30:" << endl;
	lista.imprimirAdelante();
	lista.imprimirAtras();

	return 0;                               // ¡Todo listo!
}


