#include "../Comportamientos_Jugador/jugador.hpp"

#include <iostream>
#include <queue>
#include "stack"

using namespace std;

Action ComportamientoJugador::think(Sensores sensores)
{
	int a;
	bool bateria=false;
	
	
	Action accion = actIDLE;

	
	this->pintarPrecipicios();

	uploading(sensores);

		if(sensores.nivel==0){

			current_state.fila=sensores.posF;
			current_state.columna=sensores.posC;
			current_state.orientacion=sensores.sentido;
			bien_situado=true;
		



		}else if(sensores.nivel > 0 && sensores.nivel < 4){ 

			if(sensores.terreno[0]=='G' && !bien_situado){
			current_state.fila = sensores.posF;
			current_state.columna = sensores.posC;
			current_state.orientacion= sensores.sentido;
			bien_situado=true;
			

			}
		}



		  if(!bikini ){
			if(sensores.terreno[0]== 'K'){
				
			bikini=true;
			}
			

		}

		if(!zapatillas){
			if(sensores.terreno[0]== 'D'){
				
			zapatillas=true;
			}

		}





		if(bien_situado){
		 Mapa(sensores);
		}


		if (mis_operaciones.empty())
	{
		if (!bien_situado)
		{
			find_box(sensores, 'G');
		}

		if (mis_operaciones.empty())
		{
			if ((!bikini or !zapatillas) and sensores.bateria > 1500)
			{ 
				if (!bikini)
				{
					find_box(sensores, 'K');
				}

				else if (!zapatillas)
				{ 
					find_box(sensores, 'D');
				}
			}
			else if (sensores.bateria < 1500)
			{
				find_box(sensores, 'X');
			}
		}
	}

if (	sensores.terreno[0] == 'X' and sensores.bateria < 1000)
	{
		bateria = true;
		accion=actIDLE;
	}

	if (!bateria)
	{
		if (mis_operaciones.size() > 0)
		{ 
			accion = mis_operaciones.front();
			mis_operaciones.pop();
		}else{

			accion=libertad(sensores);

		}
	}


	if (accion == actWALK)
	{ 
		if ((sensores.terreno[1] == 'M' || sensores.terreno[3] == 'M') && sensores.terreno[2] != 'M')
		{
			if (sensores.terreno[1] == 'M' && sensores.terreno[3] != 'M')
			{
				muro_izquierdas = true;
			}
			else if (sensores.terreno[1] != 'M' && sensores.terreno[3] == 'M')
			{
				muro_derechas = true;
			}
		}

		if (sensores.terreno[2] == 'M')
		{
			if (muro_izquierdas)
			{
				accion = actTURN_SR;
			
					pasos = (rand() % 30 + 1);
			
			}
			else if (muro_derechas)
			{
				accion = actTURN_L;
				accion=actTURN_SR;
				pasos = (rand() % 30 + 1);
			}
			else
			{
				accion = girar(sensores);
			}
		}
		else
		{
			if (muro_izquierdas && sensores.terreno[1] != 'M' && sensores.terreno[5] == 'M')
			{

				mis_operaciones.push(actTURN_L);
				mis_operaciones.push(actWALK);
			}
			else if (muro_derechas && sensores.terreno[3] != 'M' && sensores.terreno[7] == 'M')
			{
				mis_operaciones.push(actTURN_SR);
				mis_operaciones.push(actTURN_SR);
				mis_operaciones.push(actWALK);
			}
		}
	}



	


		

	last_action=accion;
	return accion;
}


int ComportamientoJugador::interact(Action accion, int valor)
{
	return false;
}




void ComportamientoJugador::reiniciar(Sensores sensores){

	this->bien_situado=false;
	this->girar_derecha=false;
	this->bikini=false;
	this->zapatillas=false;
	current_state.fila= rand() % 100;
	current_state.columna= rand() % 100;
	current_state.orientacion=norte;

	


	cout << " Upss , hubo um reinicio " << endl;



}

void ComportamientoJugador::find_box(Sensores sensores, unsigned char casilla)
{
	int cas = -1;

	for (int i = 1; i < sensores.terreno.size(); i++)
	{
		if (sensores.terreno[i] == casilla)
		{
			cas = i;
		}
	}

	switch (cas)
	{
	case 1: 
		
		mis_operaciones.push(actWALK);
		mis_operaciones.push(actTURN_L);
		mis_operaciones.push(actWALK);
		

		break;

	case 2: 
		mis_operaciones.push(actWALK);
		break;

	case 3: 
		mis_operaciones.push(actTURN_SR);
		mis_operaciones.push(actWALK);
		break;

	case 4:

		
		mis_operaciones.push(actTURN_L);
		mis_operaciones.push(actTURN_SR);
		mis_operaciones.push(actWALK);
		mis_operaciones.push(actWALK);
		
		
		break;

	case 5:
		mis_operaciones.push(actWALK);
		mis_operaciones.push(actWALK);
		mis_operaciones.push(actTURN_L);
		mis_operaciones.push(actWALK);

		break;

	case 6:
		mis_operaciones.push(actWALK);
		mis_operaciones.push(actWALK);
		break;

	case 7:
		
		mis_operaciones.push(actWALK);
		mis_operaciones.push(actTURN_SR);
		mis_operaciones.push(actWALK);
		

		break;

	case 8:
		mis_operaciones.push(actTURN_SR);
		mis_operaciones.push(actWALK);
		mis_operaciones.push(actWALK);
		
		break;

	case 9:
		
		mis_operaciones.push(actTURN_L);
		mis_operaciones.push(actTURN_SR);
		mis_operaciones.push(actWALK);
		mis_operaciones.push(actWALK);
		mis_operaciones.push(actWALK);
		break;

	case 10:
		
		
		mis_operaciones.push(actWALK);
		mis_operaciones.push(actTURN_L);
		mis_operaciones.push(actTURN_SR);
		mis_operaciones.push(actWALK);
		mis_operaciones.push(actWALK);

		break;

	case 11:
		mis_operaciones.push(actWALK);
		mis_operaciones.push(actWALK);
		mis_operaciones.push(actTURN_L);
		mis_operaciones.push(actTURN_SR);
		mis_operaciones.push(actWALK);
		break;

	case 12:
		
		mis_operaciones.push(actWALK);
		mis_operaciones.push(actWALK);
		mis_operaciones.push(actWALK);
		break;

	case 13:
		mis_operaciones.push(actWALK);
		mis_operaciones.push(actWALK);
		mis_operaciones.push(actTURN_SR);
		mis_operaciones.push(actWALK);
		
		break;

	case 14:
		mis_operaciones.push(actWALK);
		mis_operaciones.push(actTURN_SR);
		mis_operaciones.push(actWALK);
		mis_operaciones.push(actWALK);
		
		break;

	case 15:
		mis_operaciones.push(actTURN_SR);
		mis_operaciones.push(actWALK);
		mis_operaciones.push(actWALK);
		mis_operaciones.push(actWALK);
		break;

	default:
		break;
	}
}




bool ComportamientoJugador::casillawena(Sensores sensores){


	return ((sensores.terreno[2] == 'T' || sensores.terreno[2] == 'K' || sensores.terreno[2] == 'D' || sensores.terreno[2] == 'X' || 
	sensores.terreno[2] == 'S' || sensores.terreno[2] == 'G') && sensores.agentes[2] == '_');


}


Action ComportamientoJugador::libertad(Sensores sensores){

	Action accion=actWALK;
	bool continuar=true;


	if (pasos == 0)
	{
		continuar = false;

		if (sensores.bateria < 200)
		{
			pasos = (rand() % 10) + 1;
		}
		else
		{
			pasos = (rand() % 50) + 1;
		}
	}


	if (casillawena(sensores) && continuar)
	{
		accion = actWALK;
		pasos--;
	}
	else
	{
		
		if(sensores.terreno[2]=='M'){
		    sensores.colision==true;
			girar(sensores);
		   
		}


		
		if ((sensores.terreno[1] == 'P' || sensores.terreno[3] == 'P') || !continuar)
		{
			if (sensores.terreno[1] == 'P' && sensores.terreno[3] != 'P')
			{
				accion = actTURN_SR;
				if (sensores.bateria < 200)
				{
					pasos = (rand() % 10) + 1;
				}
				else
				{
					pasos = (rand() % 40) + 1;
				}
			}
			else if (sensores.terreno[1] == 'P' && sensores.terreno[3] == 'P')
			{
				accion = actTURN_L;
				if (sensores.bateria < 200)
				{
					pasos = (rand() % 10) + 1;
				}
				else
				{
					pasos = (rand() % 40) + 1;
				}
			}
			else
			{
				accion = girar(sensores);
			}
		}
		else if (sensores.agentes[2] == 'a')
		{

			accion = girar(sensores);
		}
		else if (sensores.agentes[2] == 'l')
		{

			accion = girar(sensores);
		}
	}



	







	return accion;
}

Action ComportamientoJugador::girar(Sensores sensores){

	Action accion;

	if(!girar_derecha){
			accion = actTURN_L;
			girar_derecha = (rand()%2==0);
			pasos=rand() % 10 + 1;
		    }
		   else{
			accion = actTURN_SR;
			girar_derecha= (rand()%2==0);
			pasos=rand() % 10 + 1;
			}
	return accion;
}

void ComportamientoJugador::uploading(Sensores sensores){

	int a;
	
	cout << "Posicion: fila " << sensores.posF << " columna " << sensores.posC;
	switch (sensores.sentido)
	{
		case norte:	  cout << " Norte\n";	break;
		case noreste: cout << " Noreste\n";	break;
		case este:    cout << " Este\n";	break;
		case sureste: cout << " Sureste\n";	break;
		case sur:     cout << " Sur\n";	break;
		case suroeste:cout << " Suroeste\n";	break;
		case oeste:   cout << " Oeste\n";	break;
		case noroeste:cout << " Noroeste\n";	break;
	}
	cout << "Terreno: ";
	for (int i=0; i<sensores.terreno.size(); i++)
		cout << sensores.terreno[i];

	cout << "  Agentes: ";
	for (int i=0; i<sensores.agentes.size(); i++)
		cout << sensores.agentes[i];

	cout << "\nColision: " << sensores.colision;
	cout << "  Reset: " << sensores.reset;
	cout << "  Vida: " << sensores.vida << endl<< endl;


	if(sensores.reset){
			reiniciar(sensores);

	}else{

	switch(last_action){
		

		case actWALK:

        switch( current_state.orientacion){

		case norte:	  current_state.fila--;	break;
		case noreste: current_state.fila--; current_state.columna++;	break;
		case este:   current_state.columna++ ;	break;
		case sureste: current_state.fila++ ;current_state.columna++ ;	break;
		case sur: current_state.fila++   ;	break;
		case suroeste: current_state.fila++ ;current_state.columna--;	break;
		case oeste: current_state.columna--  ;	break;
		case noroeste: current_state.fila--; current_state.columna--; 	break;
		}
		
		break;

		case actRUN:
		

		switch( current_state.orientacion){

		case norte:	  current_state.fila-=2;	break;
		case noreste: current_state.fila-=2; current_state.columna+=2;	break;
		case este:   current_state.columna+=2 ;	break;
		case sureste: current_state.fila+=2 ;current_state.columna+=2 ;	break;
		case sur: current_state.fila+=2   ;	break;
		case suroeste: current_state.fila+=2 ;current_state.columna-=2;	break;
		case oeste: current_state.columna-=2  ;	break;
		case noroeste: current_state.fila-=2; current_state.columna-=2; 	break;
		}


		break;
         

		case actTURN_SR:
		a= current_state.orientacion;
		a= (a+1)%8;
		current_state.orientacion = static_cast<Orientacion>(a);
		break;


		case actTURN_L:
		a= current_state.orientacion;
		a= (a+6)%8;
		current_state.orientacion = static_cast<Orientacion>(a);

		break;
	}

	}

}

void ComportamientoJugador::pintarPrecipicios(){


	for(int i = 0; i < 3; i++){
		for(int j = 0; j < mapaResultado.size() ; j++){mapaResultado[i][j] = 'P';
		mapaResultado[ mapaResultado.size() - i - 1][j] = 'P';
		mapaResultado[j][i] = 'P';
		mapaResultado[j][mapaResultado.size() -i -1] = 'P';
			}
		}

}


void ComportamientoJugador::Mapa(Sensores sensores){

	

	mapaResultado[current_state.fila][current_state.columna]= sensores.terreno[0]; 

	switch(current_state.orientacion){



		case norte:

		mapaResultado[current_state.fila - 1][current_state.columna - 1] = sensores.terreno[1];
		mapaResultado[current_state.fila - 1][current_state.columna] = sensores.terreno[2];
		mapaResultado[current_state.fila - 1][current_state.columna + 1] = sensores.terreno[3];
		mapaResultado[current_state.fila - 2][current_state.columna - 2] = sensores.terreno[4];
		mapaResultado[current_state.fila - 2][current_state.columna - 1] = sensores.terreno[5];
		mapaResultado[current_state.fila - 2][current_state.columna] = sensores.terreno[6];
		mapaResultado[current_state.fila - 2][current_state.columna + 1] = sensores.terreno[7];
		mapaResultado[current_state.fila - 2][current_state.columna + 2] = sensores.terreno[8];
		mapaResultado[current_state.fila - 3][current_state.columna - 3] = sensores.terreno[9];
		mapaResultado[current_state.fila - 3][current_state.columna - 2] = sensores.terreno[10];
		mapaResultado[current_state.fila - 3][current_state.columna - 1] = sensores.terreno[11];
		mapaResultado[current_state.fila - 3][current_state.columna] = sensores.terreno[12];
		mapaResultado[current_state.fila - 3][current_state.columna + 1] = sensores.terreno[13];
		mapaResultado[current_state.fila - 3][current_state.columna + 2] = sensores.terreno[14];
		mapaResultado[current_state.fila - 3][current_state.columna + 3] = sensores.terreno[15];
		break;

		case sur:

		mapaResultado[current_state.fila + 1][current_state.columna + 1] = sensores.terreno[1];
		mapaResultado[current_state.fila + 1][current_state.columna] = sensores.terreno[2];
		mapaResultado[current_state.fila + 1][current_state.columna - 1] = sensores.terreno[3];
		mapaResultado[current_state.fila + 2][current_state.columna + 2] = sensores.terreno[4];
		mapaResultado[current_state.fila + 2][current_state.columna + 1] = sensores.terreno[5];
		mapaResultado[current_state.fila + 2][current_state.columna] = sensores.terreno[6];
		mapaResultado[current_state.fila + 2][current_state.columna - 1] = sensores.terreno[7];
		mapaResultado[current_state.fila + 2][current_state.columna - 2] = sensores.terreno[8];
		mapaResultado[current_state.fila + 3][current_state.columna + 3] = sensores.terreno[9];
		mapaResultado[current_state.fila + 3][current_state.columna + 2] = sensores.terreno[10];
		mapaResultado[current_state.fila + 3][current_state.columna + 1] = sensores.terreno[11];
		mapaResultado[current_state.fila + 3][current_state.columna] = sensores.terreno[12];
		mapaResultado[current_state.fila + 3][current_state.columna - 1] = sensores.terreno[13];
		mapaResultado[current_state.fila + 3][current_state.columna - 2] = sensores.terreno[14];
		mapaResultado[current_state.fila + 3][current_state.columna - 3] = sensores.terreno[15];
		break;

		case este:

		mapaResultado[current_state.fila - 1][current_state.columna + 1] = sensores.terreno[1];
		mapaResultado[current_state.fila][current_state.columna + 1] = sensores.terreno[2];
		mapaResultado[current_state.fila + 1][current_state.columna + 1] = sensores.terreno[3];
		mapaResultado[current_state.fila - 2][current_state.columna + 2] = sensores.terreno[4];
		mapaResultado[current_state.fila - 1][current_state.columna + 2] = sensores.terreno[5];
		mapaResultado[current_state.fila][current_state.columna + 2] = sensores.terreno[6];
		mapaResultado[current_state.fila + 1][current_state.columna + 2] = sensores.terreno[7];
		mapaResultado[current_state.fila + 2][current_state.columna + 2] = sensores.terreno[8];
		mapaResultado[current_state.fila - 3][current_state.columna + 3] = sensores.terreno[9];
		mapaResultado[current_state.fila - 2][current_state.columna + 3] = sensores.terreno[10];
		mapaResultado[current_state.fila - 1][current_state.columna + 3] = sensores.terreno[11];
		mapaResultado[current_state.fila][current_state.columna + 3] = sensores.terreno[12];
		mapaResultado[current_state.fila + 1][current_state.columna + 3] = sensores.terreno[13];
		mapaResultado[current_state.fila + 2][current_state.columna + 3] = sensores.terreno[14];
		mapaResultado[current_state.fila + 3][current_state.columna + 3] = sensores.terreno[15];
		break;

		case oeste:

		mapaResultado[current_state.fila + 1][current_state.columna - 1] = sensores.terreno[1];
		mapaResultado[current_state.fila][current_state.columna - 1] = sensores.terreno[2];
		mapaResultado[current_state.fila - 1][current_state.columna - 1] = sensores.terreno[3];
		mapaResultado[current_state.fila + 2][current_state.columna - 2] = sensores.terreno[4];
		mapaResultado[current_state.fila + 1][current_state.columna - 2] = sensores.terreno[5];
		mapaResultado[current_state.fila][current_state.columna - 2] = sensores.terreno[6];
		mapaResultado[current_state.fila - 1][current_state.columna - 2] = sensores.terreno[7];
		mapaResultado[current_state.fila - 2][current_state.columna - 2] = sensores.terreno[8];
		mapaResultado[current_state.fila + 3][current_state.columna - 3] = sensores.terreno[9];
		mapaResultado[current_state.fila + 2][current_state.columna - 3] = sensores.terreno[10];
		mapaResultado[current_state.fila + 1][current_state.columna - 3] = sensores.terreno[11];
		mapaResultado[current_state.fila][current_state.columna - 3] = sensores.terreno[12];
		mapaResultado[current_state.fila - 1][current_state.columna - 3] = sensores.terreno[13];
		mapaResultado[current_state.fila - 2][current_state.columna - 3] = sensores.terreno[14];
		mapaResultado[current_state.fila - 3][current_state.columna - 3] = sensores.terreno[15];
		break;

		case noreste:

		mapaResultado[current_state.fila - 1][current_state.columna ] = sensores.terreno[1];
		mapaResultado[current_state.fila -1][current_state.columna + 1] = sensores.terreno[2];
		mapaResultado[current_state.fila ][current_state.columna + 1] = sensores.terreno[3];
		mapaResultado[current_state.fila - 2][current_state.columna ] = sensores.terreno[4];
		mapaResultado[current_state.fila - 2][current_state.columna + 1] = sensores.terreno[5];
		mapaResultado[current_state.fila - 2][current_state.columna + 2] = sensores.terreno[6];
		mapaResultado[current_state.fila - 1][current_state.columna + 2] = sensores.terreno[7];
		mapaResultado[current_state.fila ][current_state.columna + 2] = sensores.terreno[8];
		mapaResultado[current_state.fila - 3][current_state.columna ] = sensores.terreno[9];
		mapaResultado[current_state.fila - 3][current_state.columna + 1] = sensores.terreno[10];
		mapaResultado[current_state.fila - 3][current_state.columna + 2] = sensores.terreno[11];
		mapaResultado[current_state.fila - 3][current_state.columna + 3] = sensores.terreno[12];
		mapaResultado[current_state.fila - 2][current_state.columna + 3] = sensores.terreno[13];
		mapaResultado[current_state.fila - 1][current_state.columna + 3] = sensores.terreno[14];
		mapaResultado[current_state.fila ][current_state.columna + 3] = sensores.terreno[15];
		break;

        case noroeste:

		mapaResultado[current_state.fila ][current_state.columna - 1] = sensores.terreno[1];
		mapaResultado[current_state.fila - 1 ][current_state.columna - 1] = sensores.terreno[2];
		mapaResultado[current_state.fila - 1][current_state.columna ] = sensores.terreno[3];
		mapaResultado[current_state.fila ][current_state.columna - 2] = sensores.terreno[4];
		mapaResultado[current_state.fila - 1][current_state.columna - 2] = sensores.terreno[5];
		mapaResultado[current_state.fila -2 ][current_state.columna - 2] = sensores.terreno[6];
		mapaResultado[current_state.fila - 2][current_state.columna - 1] = sensores.terreno[7];
		mapaResultado[current_state.fila - 2][current_state.columna ] = sensores.terreno[8];
		mapaResultado[current_state.fila ][current_state.columna - 3] = sensores.terreno[9];
		mapaResultado[current_state.fila -1][current_state.columna - 3] = sensores.terreno[10];
		mapaResultado[current_state.fila - 2][current_state.columna - 3] = sensores.terreno[11];
		mapaResultado[current_state.fila - 3][current_state.columna - 3] = sensores.terreno[12];
		mapaResultado[current_state.fila - 3][current_state.columna - 2] = sensores.terreno[13];
		mapaResultado[current_state.fila - 3][current_state.columna - 1] = sensores.terreno[14];
		mapaResultado[current_state.fila - 3][current_state.columna ] = sensores.terreno[15];
		break;


		case sureste:

		mapaResultado[current_state.fila ][current_state.columna + 1] = sensores.terreno[1];
		mapaResultado[current_state.fila + 1] [current_state.columna + 1] = sensores.terreno[2];
		mapaResultado[current_state.fila + 1][current_state.columna ] = sensores.terreno[3];
		mapaResultado[current_state.fila ][current_state.columna + 2] = sensores.terreno[4];
		mapaResultado[current_state.fila + 1][current_state.columna + 2] = sensores.terreno[5];
		mapaResultado[current_state.fila + 2][current_state.columna + 2] = sensores.terreno[6];
		mapaResultado[current_state.fila + 2][current_state.columna + 1] = sensores.terreno[7];
		mapaResultado[current_state.fila + 2][current_state.columna] = sensores.terreno[8];
		mapaResultado[current_state.fila ][current_state.columna + 3] = sensores.terreno[9];
		mapaResultado[current_state.fila + 1][current_state.columna + 3] = sensores.terreno[10];
		mapaResultado[current_state.fila + 2][current_state.columna + 3] = sensores.terreno[11];
		mapaResultado[current_state.fila + 3][current_state.columna + 3] = sensores.terreno[12];
		mapaResultado[current_state.fila + 3][current_state.columna + 2] = sensores.terreno[13];
		mapaResultado[current_state.fila + 3][current_state.columna + 1] = sensores.terreno[14];
		mapaResultado[current_state.fila + 3][current_state.columna ] = sensores.terreno[15];
		break;

		case suroeste:

		mapaResultado[current_state.fila + 1][current_state.columna ] = sensores.terreno[1];
		mapaResultado[current_state.fila + 1][current_state.columna - 1] = sensores.terreno[2];
		mapaResultado[current_state.fila ][current_state.columna - 1] = sensores.terreno[3];
		mapaResultado[current_state.fila + 2][current_state.columna ] = sensores.terreno[4];
		mapaResultado[current_state.fila + 2][current_state.columna - 1] = sensores.terreno[5];
		mapaResultado[current_state.fila + 2][current_state.columna - 2] = sensores.terreno[6];
		mapaResultado[current_state.fila + 1][current_state.columna - 2] = sensores.terreno[7];
		mapaResultado[current_state.fila ][current_state.columna - 2] = sensores.terreno[8];
		mapaResultado[current_state.fila + 3][current_state.columna ] = sensores.terreno[9];
		mapaResultado[current_state.fila + 3][current_state.columna - 1] = sensores.terreno[10];
		mapaResultado[current_state.fila + 3][current_state.columna - 2] = sensores.terreno[11];
		mapaResultado[current_state.fila + 3][current_state.columna - 3] = sensores.terreno[12];
		mapaResultado[current_state.fila + 2][current_state.columna - 3] = sensores.terreno[13];
		mapaResultado[current_state.fila + 1][current_state.columna - 3] = sensores.terreno[14];
		mapaResultado[current_state.fila ][current_state.columna - 3] = sensores.terreno[15];
		break;
	}  	



}

