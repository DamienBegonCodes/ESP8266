const byte green_led = 4;
const byte red_led = 5;
const byte button = 14;
volatile bool isr_flag = false;

void IRAM_ATTR onButtonPress()
{
  isr_flag = true;
}

void setup() 
{
  Serial.begin(74880);

  pinMode(green_led, OUTPUT);
  pinMode(red_led, OUTPUT);
  pinMode(button, INPUT);

  attachInterrupt(
        digitalPinToInterrupt(button),
        onButtonPress,
        FALLING
    );

  digitalWrite(red_led, LOW);
}

void loop() 
{
  if (isr_flag)
  {
    Serial.println("Button Pressed !");
    digitalWrite(red_led, HIGH);
    delay(3000);
    digitalWrite(red_led, LOW);
    isr_flag = false;
  }
  digitalWrite(green_led, HIGH);
  delay(500);
  digitalWrite(green_led, LOW);
  delay(500);
}
