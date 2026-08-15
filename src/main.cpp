#include <Arduino.h>

int opcao;
String escolha;

bool abricofre = false;
String senha;
String senhaCorreta = "1234";
int tentativas = 1;

void menu(){
  Serial.println("=== COFRE ===");
  Serial.println("1 - Abrir Cofre");
  Serial.println("2 - Informações");
  Serial.println("3 - Sair");
  Serial.println("Escolha uma opcao: ");
}

void setup(){
  Serial.begin(9600);
  Serial.setTimeout(9000);
  menu();
}

void loop(){

  if(abricofre){
    if(Serial.available()){

      senha = Serial.readStringUntil('\n');
      senha.trim();

      if(senha == senhaCorreta){
        Serial.println("Cofre Aberto");
        abricofre = false;
        menu();
      }else{
        Serial.println("Senha errada");
        Serial.print("Tentativa ");
        Serial.println(tentativas);
        tentativas++;

          if(tentativas >= 4){
            Serial.println("Bloqueado aguarde 5s");
            abricofre = false;
            menu();
          }
      }
    }
    return;
  }

  if(Serial.available()){

    escolha = Serial.readStringUntil('\n');
    escolha.trim();
    opcao = escolha.toInt();

  switch(opcao){
    case 1:
    Serial.println("Digite a senha: ");
    abricofre = true;
  
    break;
    case 2:
    Serial.println("Informações");
    menu();
    break;
    case 3:
    Serial.println("Saindo..");
    delay(500);
    menu();
    break;
    default:
    Serial.println("Escolha Inválida");
    menu();
    break;
  }
  }

}