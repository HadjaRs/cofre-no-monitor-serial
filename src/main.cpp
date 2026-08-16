#include <Arduino.h>

int opcao;
String escolha;

bool abricofre = false;
String senha;
String senhaCorreta = "1234";
int tentativas = 1;

bool bloqueado = false;
unsigned long tempoblock;

bool alteraSenha = false;
String senhaAtual;
String novaSenha;
int estadoAlterar = 0;

void menu(){
  Serial.println();
  Serial.println("=== COFRE ===");
  Serial.println("1 - Abrir Cofre");
  Serial.println("2 - Informações");
  Serial.println("3 - Alterar Senha");
  Serial.println("Escolha uma opcao: ");
}

void setup(){
  Serial.begin(9600);
  Serial.setTimeout(10000);
  menu();
}

void loop(){

  if(bloqueado){
    if(millis() - tempoblock >= 5000){
      bloqueado = false;
      tentativas = 1;
      menu();
    }
    return;
  }

  if(abricofre){
    if(Serial.available()){

      senha = Serial.readStringUntil('\n');
      senha.trim();

      if(senha == senhaCorreta){
        Serial.println("Cofre Aberto");
        abricofre = false;
        tentativas = 1;
        menu();
      }else{
        Serial.println("Senha errada");
        Serial.print("Tentativa ");
        Serial.println(tentativas);
        tentativas++;

          if(tentativas >= 4){
            Serial.println("Bloqueado aguarde 5s");
            abricofre = false;
            tempoblock = millis();
            bloqueado = true;       
          }
      }
    }
    return;
  }

  if(alteraSenha){
    if(Serial.available()){
     if(estadoAlterar == 1){

      senhaAtual = Serial.readStringUntil('\n');
      senhaAtual.trim();

      if(senhaAtual == senhaCorreta){
      Serial.println("Digite a nova senha: ");
      estadoAlterar = 2;
      }else{
      Serial.println("Senha Errada. Voltando..");
      alteraSenha = false;
      menu();
    }

  }else if(estadoAlterar == 2){
    novaSenha = Serial.readStringUntil('\n');
    novaSenha.trim();
    Serial.println("Senha Alterada");
    senhaCorreta = novaSenha;
    alteraSenha = false;
    menu();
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
    Serial.println("Informações \n A senha é uma sequencia de numeros inteiros");
    menu();
    break;
    case 3:
    Serial.println("Digite a senha atual: ");
    alteraSenha = true;
    estadoAlterar = 1;
    break;
    default:
    Serial.println("Escolha Inválida");
    menu();
    break;
  }
  }

}