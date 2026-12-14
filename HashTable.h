#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"

#include "../P1/ListLinked.h"

template <typename V>
class HashTable: public Dict<V> {

    private:
        int n;
		int max;
		ListLinked<TableEntry<V>>* table;

		int h(std::string key){
			int suma = 0;
			for(int i=0; i<key.size();i++){
				suma += int(key.at(i));
			}
			return suma % max;
		}

    public:
        HashTable(int size){
			table = new ListLinked<TableEntry<V>>[size];
			n = 0;
			max = size;
		}
        
		~HashTable(){
			delete[] table;
		}

		int capacity(){
			return max;
		}

		void insert(std::string key, V value) override {
			int pos = h(key);
			for(int i = 0; i<table[pos].size(); i++){
				TableEntry<V> entry = table[pos].get(i);
				if(entry.key == key){
					throw std::runtime_error("la llave '"+ key + "' ya existe en el diccionario");
				}
			}
			TableEntry<V> newtable(key,value);
			table[pos].prepend(newtable);
			n++;
			//Inserta el par key->value en el diccionario. Lanza una excepción std::runtime_error si key ya existe en el diccionario.
		}

		V search(std::string key) override {
			int pos = h(key);
			for(int i = 0; i<table[pos].size(); i++){
				TableEntry<V> entry = table[pos].get(i);
				if(entry.key == key){
					return entry.value;
				}
			}
			throw std::runtime_error("en el diccionario no hay valor vinculado a la llave '"+ key +"'");
			//Busca el valor correspondiente a key. Devuelve el valor value asociado si key está en el diccionario. Si no se encuentra, lanza una excepción std::runtime_error.
		}

		V remove(std::string key) override {
			int pos = h(key);
			for(int i = 0; i<table[pos].size(); i++){
				TableEntry<V> entry = table[pos].get(i);
				if(entry.key == key){
					V temp = entry.value;
					table[pos].remove(i);
					n--;
					return temp;
				}
			}
			throw std::runtime_error("en el diccionario no hay par llave->valor con la llave '"+ key + "'");		
			//Elimina el par key->value si se encuentra en el diccionario. Si no se encuentra, lanza una excepción std::runtime_error.
		}

		int entries() override {
			return n;
		}

		V operator[](std::string key){
			return search(key);
			//Sobrecarga del operador []. Devuelve el valor correspondiente a key. Si no existe, lanza la excepción std::runtime_error
		}

		friend std::ostream& operator<<(std::ostream &out,const HashTable<V> &th){
			out << "HashTable [entries: " << th.n << ", capacity: "<< th.max << "]" << "\n" << "==============" << "\n";
			for(int i = 0; i<th.max; i++){
				out << "\n" << "== Cubeta " << i << " ==" << "\n\n";
				out << "List => [";

				for(int j=0; j<th.table[i].size(); j++){
					TableEntry<V> entry = th.table[i].get(j);
					out << "\n  ('"<< entry.key <<"' => "<< entry.value <<")";
					//luego me he dado cuenta que también puedo poner:
					//out << "\n  " << entry;
					//pero lo dejo como está porque también me ha funcionado
				}
				if(th.table[i].size()!=0){
					out << "\n";
				}

				out << "]" << "\n";
			}
			out << "\n==============";
			return out;
		}
};

#endif
