// Declare global variables
int num1, num2;  // Variables to store numbers entered by the user
int result;        // Variable to store the result of the operation
char op;           // Variable to store the operation selected by the user

// Function prototypes
int add(short a, short b);
int subtract(short a, short b);
int multiply(short a, short b);
int isEven(short a);

void setup() {
  Serial.begin(9600); // Start serial communication
  Serial.println("Calculator: Only single-digit numbers (0-9)");
}

void loop() {
  // Display menu options
  Serial.println("Choose an operation:");
  Serial.println("1. Addition");
  Serial.println("2. Subtraction");
  Serial.println("3. Multiplication");
  Serial.println("4. Check if even (0=yes, 1=no)");

  // Wait until user chooses an option
  while (Serial.available() == 0) {}
  op = Serial.read();  // Read operation
  Serial.print("You chose option: ");
  Serial.println(op);

  delay(100);
  clearBuffer(); // 🚨 Clean buffer before asking for numbers

  // Ask for first number
  Serial.println("Enter the first number:");
  while (Serial.available() == 0) {}
  num1 = Serial.parseInt();
  Serial.print("First number: ");
  Serial.println(num1);

  delay(100);
  clearBuffer(); // 🚨 Clean buffer again

  if (op == '4') {
    result = isEven(num1);
  } else {
    // Ask for second number
    Serial.println("Enter the second number:");
    while (Serial.available() == 0) {}
    num2 = Serial.parseInt();
    Serial.print("Second number: ");
    Serial.println(num2);

    delay(100);
    clearBuffer(); // 🚨 Clean buffer again

    // Perform chosen operation
    switch (op) {
      case '1': result = add(num1, num2); break;
      case '2': result = subtract(num1, num2); break;
      case '3': result = multiply(num1, num2); break;
      default: Serial.println("Invalid option!"); break;
    }
  }

  // Print result
  Serial.print("Result = ");
  Serial.println(result);

  delay(2000); // Short delay before restarting
}

// Function to clear the Serial buffer
void clearBuffer() {
  while (Serial.available() > 0) {
    Serial.read();
  }
}

// Function definitions
int add(short a, short b) { return a + b; }
int subtract(short a, short b) { return a - b; }
int multiply(short a, short b) {
  int sum = 0;
  for (int i = 0; i < b; i++) {
    sum += a;
  }
  return sum;
}
int isEven(short a) { return a % 2; }
