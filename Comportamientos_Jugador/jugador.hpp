#ifndef COMPORTAMIENTOJUGADOR_H
#define COMPORTAMIENTOJUGADOR_H

#include  "../include/comportamientos/comportamiento.hpp"
#include "queue"
#include "stack"
#include "stdlib.h"

using namespace std;

class ComportamientoJugador : public Comportamiento{


struct estado{

  int fila;
  int columna;
  Orientacion orientacion;
};


  public:
    ComportamientoJugador(unsigned int size) : Comportamiento(size){
      // Constructor de la clase
      // Dar el valor inicial a las variables de estado
      current_state.fila=99;
      current_state.columna=99;
      current_state.orientacion=norte;

      last_action =actIDLE;

      girar_derecha=false;
      bien_situado=false;
      pasos=(rand() % 40 + 1);
      bikini=false;
      zapatillas=false;
      muro_izquierdas=false;
      muro_derechas=false;
      contador=0;



    }

    ComportamientoJugador(const ComportamientoJugador & comport) : Comportamiento(comport){}
    ~ComportamientoJugador(){}

    Action think(Sensores sensores);
    int interact(Action accion, int valor);
    void Mapa(Sensores sensores);
    void reiniciar(Sensores sensores);
    void find_box(Sensores sensores , unsigned char obejeto);
    bool casillawena(Sensores sensores);
    Action libertad(Sensores sensores);
    Action girar(Sensores sensores);
    Action salirAguaOBosque(Sensores sensores, unsigned char terreno);
    void uploading(Sensores sensores);
    void pintarPrecipicios();



  private:
  // Declarar aquí las variables de estado

  estado current_state;
  Action last_action;
  bool girar_derecha, bien_situado;
  bool bikini, zapatillas; 
  int pasos;
  queue<Action> mis_operaciones;
  bool muro_izquierdas;
  bool muro_derechas;
  int contador;
 
 
};
#endif
