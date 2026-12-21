const uint8_t green_led = 4;
const uint8_t red_led = 5;
const uint8_t blue_led = 2;
const uint8_t red_led_button = 14;
const uint8_t blue_led_button = 12;

enum EventType : uint8_t
{
  BLUE_LED_BUTTON,
  RED_LED_BUTTON
};

#define QUEUE_SIZE 8
#define QUEUE_MASK (QUEUE_SIZE - 1)

#define MEMORY_BARRIER() __asm__ __volatile__("" ::: "memory")

// Ring Buffer
EventType queue[QUEUE_SIZE];

volatile uint8_t head = 0;
volatile uint8_t tail = 0;

bool IRAM_ATTR enqueue(EventType event)
{
  uint8_t next_head = (head + 1) & QUEUE_MASK;

  // Ring Buffer is full
  if (next_head == tail)
  {
    return false;
  }

  // Publish event
  queue[head] = event;
  head = next_head;
  
  return true;
}

bool dequeue()
{
  uint8_t current_tail = tail;

  // Ring Buffer is empty
  if (head == current_tail)
  {
    return false;
  }

  if (queue[current_tail] == BLUE_LED_BUTTON)
  {
    Serial.println("Blue Button Pressed !");
    digitalWrite(blue_led, HIGH);
    delay(3000);
    digitalWrite(blue_led, LOW);
  }
  else
  {
    Serial.println("Red Button Pressed !");
    digitalWrite(red_led, HIGH);
    delay(3000);
    digitalWrite(red_led, LOW);
  }

  MEMORY_BARRIER();

  tail = (current_tail + 1) & QUEUE_MASK;

  return true;
}

void IRAM_ATTR onRedLEDButtonPress()
{
  enqueue(RED_LED_BUTTON);
}

void IRAM_ATTR onBlueLEDButtonPress()
{
  enqueue(BLUE_LED_BUTTON);
}

void setup() 
{
  Serial.begin(74880);

  pinMode(green_led, OUTPUT);
  pinMode(red_led, OUTPUT);
  pinMode(blue_led, OUTPUT);

  pinMode(red_led_button, INPUT);
  pinMode(blue_led_button, INPUT);

  attachInterrupt(
        digitalPinToInterrupt(red_led_button),
        onRedLEDButtonPress,
        FALLING
  );

  attachInterrupt(
      digitalPinToInterrupt(blue_led_button),
      onBlueLEDButtonPress,
      FALLING
  );

  digitalWrite(red_led, LOW);
  digitalWrite(blue_led, LOW);
}

void loop() 
{
  while (dequeue()) {}
  
  digitalWrite(green_led, HIGH);
  delay(500);
  digitalWrite(green_led, LOW);
  delay(500);
}
