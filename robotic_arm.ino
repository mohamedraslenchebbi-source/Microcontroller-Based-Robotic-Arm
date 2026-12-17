#include <ESP32Servo.h>
#include <math.h>

Servo servos[5];

#define GRIPPER_OPEN 30
#define GRIPPER_CLOSED 90

const int servoPins[5] = {13, 12, 14, 27, 26};

const float L1 = 120.0;
const float L2 = 100.0;
const float PICK_X = 150.0;
const float PICK_Y = 100.0;

const float PLACE_X = 100.0;
const float PLACE_Y = 150.0;

int currentPositions[5] = {90, 90, 90, 90, 90};
bool emergencyStop = false;
// -----------------------------
// SMOOTH MOVEMENT
// -----------------------------
void checkEmergencyStop() {
  while (Serial.available() > 0) {
    char command = Serial.read();

    if (command == 'S' || command == 's') {
      emergencyStop = true;
      Serial.println("\n!!! EMERGENCY STOP ACTIVATED !!!");
    }
  }
}


bool moveArmSmooth(int target[5]) {
  bool moving = true;

  while (moving) {

  checkEmergencyStop();

  if (emergencyStop) {
    Serial.println("EMERGENCY STOP ACTIVATED!");
    return false;
  }

    moving = false;

    for (int i = 0; i < 5; i++) {

      if (currentPositions[i] < target[i]) {
        currentPositions[i]++;
        moving = true;
      }
      else if (currentPositions[i] > target[i]) {
        currentPositions[i]--;
        moving = true;
      }

      servos[i].write(currentPositions[i]);
    }

    delay(20);
  }

  return true;
}


void openGripper() {
  currentPositions[4] = GRIPPER_OPEN;
  servos[4].write(GRIPPER_OPEN);
  Serial.println("Gripper: OPEN");
}

void closeGripper() {
  currentPositions[4] = GRIPPER_CLOSED;
  servos[4].write(GRIPPER_CLOSED);
  Serial.println("Gripper: CLOSED");
}
// -----------------------------
// INVERSE KINEMATICS
// -----------------------------

bool calculateIK(float x, float y,
                 float &shoulder, float &elbow) {

  float distance = sqrt(x*x + y*y);

  if (distance < fabs(L1 - L2) ||
      distance > L1 + L2) {
    return false;
  }

  float c2 = (x*x + y*y - L1*L1 - L2*L2)
             / (2 * L1 * L2);

  if (c2 < -1.0 || c2 > 1.0) {
    return false;
  }

  float t2 = acos(c2);

  float t1 = atan2(y, x) -
             atan2(L2 * sin(t2),
                   L1 + L2 * cos(t2));

  shoulder = degrees(t1);
  elbow = degrees(t2);

  return true;
}

// -----------------------------
// MOVE TO POSITION
// -----------------------------

bool moveToPosition(float x, float y) {

  float shoulder, elbow;

  Serial.println("\nCalculating inverse kinematics...");

  if (!calculateIK(x, y, shoulder, elbow)) {
    Serial.println("ERROR: Target unreachable!");
    return false;
  }

  int shoulderServo = 90 + round(shoulder);
  int elbowServo = 90 + round(elbow);

  int target[5] = {
    90,
    shoulderServo,
    elbowServo,
    90,
    90
  };

  for (int i = 0; i < 5; i++) {
    if (target[i] < 0 || target[i] > 180) {
      Serial.println("ERROR: Servo angle out of range!");
      return false;
    }
  }

  Serial.print("Shoulder servo: ");
  Serial.println(shoulderServo);

  Serial.print("Elbow servo: ");
  Serial.println(elbowServo);

  Serial.println("Moving robotic arm...");

  if (!moveArmSmooth(target)) {
  Serial.println("Movement interrupted!");
  return false;
 }

 Serial.println("Target reached!");
 return true;
}
 


void pickAndPlace() {

  Serial.println("\n===== PICK AND PLACE STARTED =====");

  // Check emergency stop
  if (emergencyStop) {
    Serial.println("ERROR: Emergency Stop is active!");
    Serial.println("Pick and Place aborted.");
    return;
  }

  // 1. Open gripper
  openGripper();
  delay(500);

  if (emergencyStop) {
    Serial.println("Pick and Place interrupted!");
    return;
  }

  // 2. Move to PICK position
  Serial.println("Moving to PICK position...");

  if (!moveToPosition(PICK_X, PICK_Y)) {

  if (emergencyStop) {
    Serial.println("Pick and Place interrupted by Emergency Stop!");
  } else {
    Serial.println("ERROR: Cannot reach PICK position!");
  }

  Serial.println("Pick and Place aborted.");
  return;
  }

  if (emergencyStop) {
    Serial.println("Pick and Place interrupted!");
    return;
  }

  // 3. Grip object
  Serial.println("Gripping object...");
  closeGripper();
  delay(500);

  if (emergencyStop) {
    Serial.println("Pick and Place interrupted!");
    return;
  }

  // 4. Move to PLACE position
  Serial.println("Moving to PLACE position...");

  if (!moveToPosition(PLACE_X, PLACE_Y)) {

  if (emergencyStop) {
    Serial.println("Pick and Place interrupted by Emergency Stop!");
  } else {
    Serial.println("ERROR: Cannot reach PLACE position!");
  }

  Serial.println("Pick and Place aborted.");
  return;
 }

  if (emergencyStop) {
    Serial.println("Pick and Place interrupted!");
    return;
  }

  // 5. Release object
  Serial.println("Releasing object...");
  openGripper();
  delay(500);

  if (emergencyStop) {
    Serial.println("Pick and Place interrupted!");
    return;
  }

  Serial.println("===== PICK AND PLACE COMPLETED =====");
}



// -----------------------------
// INTERACTIVE LOOP
// -----------------------------

void showMenu() {

  Serial.println("\n========== ROBOTIC ARM MENU ==========");
  Serial.println("P       : Automatic Pick & Place");
  Serial.println("S       : Emergency Stop");
  Serial.println("R       : Reset Emergency Stop");
  Serial.println("O       : Open gripper");
  Serial.println("C       : Close gripper");
  Serial.println("X,Y     : Move to coordinates");
  Serial.println("H       : Display help menu");
  Serial.println("======================================");

}

void setup() {

  Serial.begin(115200);
  Serial.setTimeout(10000);

  for (int i = 0; i < 5; i++) {
    servos[i].setPeriodHertz(50);
    servos[i].attach(servoPins[i], 500, 2400);
    servos[i].write(90);
  }

  Serial.println("\n==============================");
  Serial.println("ROBOTIC ARM CONTROL SYSTEM");
  Serial.println("==============================");

  Serial.println("Enter X,Y or O/C/P:");
  showMenu();
}


void loop() {

  if (Serial.available() > 0) {

    String input = Serial.readStringUntil('\n');
    input.trim();
    
    if (input.equalsIgnoreCase("S")) {
      emergencyStop = true;
      Serial.println("EMERGENCY STOP REQUESTED!");
      return;
    }
    if (input.equalsIgnoreCase("R")) {
      emergencyStop = false;
      Serial.println("Emergency Stop RESET!");
      Serial.println("Robot ready.");
     return;
    }
    if (input.length() == 0) {
      return;
    }

    if (emergencyStop) {
      Serial.println("ERROR: Emergency Stop is active!");
      Serial.println("Send R to reset the system.");
     return;
    }

    // Gripper commands
    if (input.equalsIgnoreCase("O")) {
      openGripper();
      return;
    }
    if (input.equalsIgnoreCase("P")) {
      pickAndPlace();
      Serial.println("\nEnter X,Y or O/C/P:");
      return;
}
    if (input.equalsIgnoreCase("C")) {
      closeGripper();
      return;
    }

    // Coordinate input: X,Y
    int separator = input.indexOf(',');

    if (separator > 0) {

      float x = input.substring(0, separator).toFloat();
      float y = input.substring(separator + 1).toFloat();

      Serial.print("Target X: ");
      Serial.println(x);

      Serial.print("Target Y: ");
      Serial.println(y);

      moveToPosition(x, y);

      Serial.println("\nEnter X,Y or O/C:");

    } else {
      Serial.println("Invalid command!");
      Serial.println("Use X,Y (example: 150,100), O or C.");
    }
  }
}