#include<iostream>
using namespace std;

struct Nodo {
	int dato;                           // El valor que guardamos
	Nodo* siguiente;                    // Puntero que apunta al siguiente nodo
};

class ListaSimple {
private:
	Nodo* cabeza;                       // El inicio de mi lista
public:
	ListaSimple() : cabeza(nullptr) {}  // Empiezo con la lista vacía

	void insertarInicio(int valor) {
		Nodo* nuevo = new Nodo;         // Pido memoria para el nuevo nodo
		nuevo->dato = valor;            // Le meto el número
		nuevo->siguiente = cabeza;      // El nuevo apunta a lo que antes era el inicio
		cabeza = nuevo;                 // IMPORTANTE: Ahora la cabeza es el nuevo nodo
	}

	void imprimir() {
		Nodo* actual = cabeza;          // Empiezo a recorrer desde la cabeza
		while (actual != nullptr) {      // Mientras no llegue al final (null)
			cout << actual->dato << "->"; // Imprimo el número
			actual = actual->siguiente; // PASO CLAVE: Me muevo al siguiente nodo
		}
		cout << "NULL" << endl;         // Al final de todo pongo NULL
	}

	void eliminar(int valor) {
		Nodo* actual = cabeza;          // Empiezo a buscar desde el inicio
		Nodo* anterior = nullptr;       // Necesito este para no romper la cadena

		while (actual != nullptr && actual->dato != valor) {
			anterior = actual;          // Guardo el actual como "anterior"
			actual = actual->siguiente; // Me muevo al siguiente
		}

		if (actual == nullptr) {        // Si llegué al final y no lo encontré
			cout << "valor no encontrado." << endl;
			return;                     // Me salgo para no intentar borrar nada
		}

		if (anterior == nullptr) {      // Si el que voy a borrar es el primero
			cabeza = actual->siguiente; // La cabeza ahora es el segundo
		}
		else {
			anterior->siguiente = actual->siguiente; // El de atrás se salta al actual
		}

		delete actual;                  // Libero la memoria del nodo
		cout << "valor eliminado: " << valor << endl;
	}

	~ListaSimple() {                    // Destructor para limpiar toda la memoria
		Nodo* actual = cabeza;
		while (actual != nullptr) {
			Nodo* siguente = actual->siguiente;
			delete actual;              // Borro el nodo actual
			actual = siguente;          // Me paso al siguiente antes de perderlo
		}
	}
};

int main() {
	ListaSimple lista;
	lista.insertarInicio(20);           // Meto el 20
	lista.insertarInicio(30);           // Meto el 30 (ahora es el primero)
	lista.insertarInicio(40);           // Meto el 40 (va hasta el frente)

	cout << "lista despues de insercion:" << endl;
	lista.imprimir();                   // Debería mostrar: 40->30->20->NULL

	lista.eliminar(30);                 // Quitamos el 30
	cout << "Lista despues de eliminar 30:" << endl;
	lista.imprimir();                   // Debería mostrar: 40->20->NULL

	return 0;
}