/*
===========================================================
 XIAO ESP32-S3 + MAX7219
 Juego de la Serpiente
 Comunicación por Bit-Banging
===========================================================
*/

#define DIN_PIN  2      // D1 (GPIO2)
#define CS_PIN   3      // D2 (GPIO3)
#define CLK_PIN  4      // D3 (GPIO4)

//--------------------------------------------------
// Registros MAX7219
//--------------------------------------------------

#define REG_DECODEMODE  0x09
#define REG_INTENSITY   0x0A
#define REG_SCANLIMIT   0x0B
#define REG_SHUTDOWN    0x0C
#define REG_DISPLAYTEST 0x0F

//--------------------------------------------------
// Funciones básicas MAX7219
//--------------------------------------------------

void ShiftOutByte(byte data)
{
  for (int i = 7; i >= 0; i--)
  {
    digitalWrite(CLK_PIN, LOW);

    digitalWrite(DIN_PIN, (data >> i) & 1);

    digitalWrite(CLK_PIN, HIGH);
  }
}

void Max7219Write(byte reg, byte data)
{
  digitalWrite(CS_PIN, LOW);

  ShiftOutByte(reg);
  ShiftOutByte(data);

  digitalWrite(CS_PIN, HIGH);
}

void Max7219Clear()
{
  for (byte i = 1; i <= 8; i++)
  {
    Max7219Write(i, 0x00);
  }
}

void Max7219Init()
{
  Max7219Write(REG_DECODEMODE, 0x00);
  Max7219Write(REG_INTENSITY, 0x08);
  Max7219Write(REG_SCANLIMIT, 0x07);
  Max7219Write(REG_DISPLAYTEST, 0x00);
  Max7219Write(REG_SHUTDOWN, 0x01);

  Max7219Clear();
}

//////////////////////////////////////////////////////////
// Variables del juego
//////////////////////////////////////////////////////////

const byte MAX_LENGTH = 64;

byte snakeX[MAX_LENGTH];
byte snakeY[MAX_LENGTH];

byte snakeLength = 3;

byte foodX;
byte foodY;

// Dirección:
// 0 = Arriba
// 1 = Derecha
// 2 = Abajo
// 3 = Izquierda
byte dir = 1;

byte matrix[8];

unsigned long previousMove = 0;

const unsigned long moveTime = 250;
//////////////////////////////////////////////////////////
// Limpia el buffer de la matriz
//////////////////////////////////////////////////////////

void ClearBuffer()
{
  for (byte i = 0; i < 8; i++)
  {
    matrix[i] = 0x00;
  }
}

//////////////////////////////////////////////////////////
// Enciende un pixel en el buffer
// x = columna (0-7)
// y = fila (0-7)
//////////////////////////////////////////////////////////

void SetPixel(byte x, byte y)
{
  matrix[y] |= (1 << x);
}

//////////////////////////////////////////////////////////
// Envía el buffer completo al MAX7219
//////////////////////////////////////////////////////////

void DrawMatrix()
{
  for (byte row = 0; row < 8; row++)
  {
    Max7219Write(row + 1, matrix[row]);
  }
}

//////////////////////////////////////////////////////////
// Dibuja la serpiente y la comida
//////////////////////////////////////////////////////////

void RefreshScreen()
{
  ClearBuffer();

  // Dibujar comida
  SetPixel(foodX, foodY);

  // Dibujar serpiente
  for (byte i = 0; i < snakeLength; i++)
  {
    SetPixel(snakeX[i], snakeY[i]);
  }

  DrawMatrix();
}

//////////////////////////////////////////////////////////
// Verifica si una posición pertenece a la serpiente
//////////////////////////////////////////////////////////

bool SnakeHere(byte x, byte y)
{
  for (byte i = 0; i < snakeLength; i++)
  {
    if ((snakeX[i] == x) && (snakeY[i] == y))
    {
      return true;
    }
  }

  return false;
}

//////////////////////////////////////////////////////////
// Genera una comida en una posición aleatoria
//////////////////////////////////////////////////////////

void GenerateFood()
{
  do
  {
    foodX = random(0, 8);
    foodY = random(0, 8);

  } while (SnakeHere(foodX, foodY));
}
//////////////////////////////////////////////////////////
// Lee comandos desde el monitor serial
// w = Arriba
// d = Derecha
// s = Abajo
// a = Izquierda
//////////////////////////////////////////////////////////

void ReadSerial()
{
  if (Serial.available() > 0)
  {
    char c = Serial.read();

    switch (c)
    {
      case 'w':
      case 'W':
        if (dir != 2)
          dir = 0;
        break;

      case 'd':
      case 'D':
        if (dir != 3)
          dir = 1;
        break;

      case 's':
      case 'S':
        if (dir != 0)
          dir = 2;
        break;

      case 'a':
      case 'A':
        if (dir != 1)
          dir = 3;
        break;
    }

    // Elimina ENTER ('\r' y '\n') del buffer serial
    while (Serial.available() > 0)
    {
      Serial.read();
    }
  }
}

//////////////////////////////////////////////////////////
// Mueve la serpiente
//////////////////////////////////////////////////////////

void MoveSnake()
{
  byte newX = snakeX[0];
  byte newY = snakeY[0];

  // Calcular nueva posición de la cabeza
  switch (dir)
  {
    case 0:   // Arriba
      if (newY == 0)
        newY = 7;
      else
        newY--;
      break;

    case 1:   // Derecha
      if (newX == 7)
        newX = 0;
      else
        newX++;
      break;

    case 2:   // Abajo
      if (newY == 7)
        newY = 0;
      else
        newY++;
      break;

    case 3:   // Izquierda
      if (newX == 0)
        newX = 7;
      else
        newX--;
      break;
  }

  //------------------------------------------------
  // ¿La serpiente comió?
  //------------------------------------------------

  bool grow = false;

  if ((newX == foodX) && (newY == foodY))
  {
    grow = true;

    if (snakeLength < MAX_LENGTH)
      snakeLength++;

    GenerateFood();
  }

  //------------------------------------------------
  // Mover el cuerpo
  //------------------------------------------------

  for (int i = snakeLength - 1; i > 0; i--)
  {
    snakeX[i] = snakeX[i - 1];
    snakeY[i] = snakeY[i - 1];
  }

  //------------------------------------------------
  // Colocar la nueva cabeza
  //------------------------------------------------

  snakeX[0] = newX;
  snakeY[0] = newY;

  //------------------------------------------------
  // Dibujar
  //------------------------------------------------

  RefreshScreen();
}
//////////////////////////////////////////////////////////
// Inicializa la serpiente
//////////////////////////////////////////////////////////

void InitSnake()
{
  snakeLength = 3;

  // Dirección inicial: Derecha
  dir = 1;

  // Cabeza
  snakeX[0] = 4;
  snakeY[0] = 3;

  // Cuerpo
  snakeX[1] = 3;
  snakeY[1] = 3;

  // Cola
  snakeX[2] = 2;
  snakeY[2] = 3;

  GenerateFood();

  RefreshScreen();
}

//////////////////////////////////////////////////////////
// SETUP
//////////////////////////////////////////////////////////

void setup()
{
  pinMode(DIN_PIN, OUTPUT);
  pinMode(CLK_PIN, OUTPUT);
  pinMode(CS_PIN, OUTPUT);

  digitalWrite(DIN_PIN, LOW);
  digitalWrite(CLK_PIN, LOW);
  digitalWrite(CS_PIN, HIGH);

  Serial.begin(115200);

  // Semilla aleatoria para ESP32-S3
  randomSeed(esp_random());

  Max7219Init();

  InitSnake();

  previousMove = millis();

  Serial.println();
  Serial.println("=================================");
  Serial.println(" Juego Snake - MAX7219");
  Serial.println("=================================");
  Serial.println("Controles:");
  Serial.println("w = Arriba");
  Serial.println("a = Izquierda");
  Serial.println("s = Abajo");
  Serial.println("d = Derecha");
  Serial.println("=================================");
}

//////////////////////////////////////////////////////////
// LOOP
//////////////////////////////////////////////////////////

void loop()
{
  // Revisar si llegó un comando por Serial
  ReadSerial();

  // Mover la serpiente cada 250 ms
  if (millis() - previousMove >= moveTime)
  {
    previousMove = millis();

    MoveSnake();
  }
}