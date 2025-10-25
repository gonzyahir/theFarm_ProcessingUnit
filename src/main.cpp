#include <Arduino.h>
#include <P1AM.h>

// Block is placed on outside of kilm. THe light barrier is broken
// THe doors open

int modInput = 1;
int modOutput = 2;
int lightBarrierKilm = 9;
int valveKilmDoor = 13;
int compressor = 10;
int ovenFeederMotorExtend = 6;
int ovenFeederMotorRetract = 5;
int ovenInsideSwitch = 6;
int ovenOutsideSwitch = 7;
int bakingLED = 9;
int GripperToOven = 7;
int GripperToTurntable = 8;
int GripperOvenSwitch = 8;
int GripperTurntableSwitch = 5;
int gripperLower = 12;
int gripperVacuum = 11;
int turntableVacuumSwitch = 1;
int turntableConveyorSwitch = 2;
int turntableSawSwitch = 4;
int turntableCW = 1;
int turntableCCW = 2;
int sawMotor = 4;
int ejectPiston = 14;
int conveyorBeltMotor = 3;
int endLightBarrier = 3;


int time;
int bakeTime = 30; // Time it takes to bake part
int sawTime = 50;

enum machineStates {
  waiting,
  retracting,
  baking,
  extending,
  suctionGripperToOven,
  gripperDownOven,
  suctionGripperToTurntable,
  gripperDownTurntable,
  turntableToSaw, 
  sawing,
  turntableToConveyor,
  ejectObject,
  conveyorBelt
};

machineStates currentState = waiting;

void setup() {
  Serial.begin(9600);

  while (!P1.init()) {
    delay(1);
  }

  P1.writeDiscrete(true, modOutput, compressor);

}

void loop() {
  switch (currentState) {
    case waiting:
      while (!P1.readDiscrete(modInput, turntableVacuumSwitch)) {
        P1.writeDiscrete(true, modOutput, turntableCCW);
      }
      P1.writeDiscrete(false, modOutput, turntableCCW);
      
      while (P1.readDiscrete(modInput, lightBarrierKilm)) {
        P1.writeDiscrete(false, modOutput, valveKilmDoor);
       }
      P1.writeDiscrete(true, modOutput, valveKilmDoor);
      delay(250);
      currentState = retracting;
    break;

    case retracting:
      while (!P1.readDiscrete(modInput, ovenInsideSwitch)) {
        P1.writeDiscrete(true, modOutput, ovenFeederMotorRetract);
        Serial.println("Going into oven");
        }
      P1.writeDiscrete(false, modOutput, ovenFeederMotorRetract);
      currentState = baking;
    break;

    case baking:
      P1.writeDiscrete(false, modOutput, valveKilmDoor);
      time = 0;
      while (time < bakeTime) {
        P1.writeDiscrete(true, modOutput, bakingLED);
        time++;
        delay(100);
      }
      P1.writeDiscrete(false, modOutput, bakingLED);
      currentState = extending;
    break;
    
    case extending:
      P1.writeDiscrete(true, modOutput, valveKilmDoor);
      while (!P1.readDiscrete(modInput, ovenOutsideSwitch)) {
        P1.writeDiscrete(true, modOutput, ovenFeederMotorExtend);
      }
      P1.writeDiscrete(false, modOutput, ovenFeederMotorExtend);
      currentState = suctionGripperToOven;
    break;

    case suctionGripperToOven:
      P1.writeDiscrete(false, modOutput, valveKilmDoor);
      while (!P1.readDiscrete(modInput, GripperOvenSwitch)) {
        P1.writeDiscrete(true, modOutput, GripperToOven);
      }
      P1.writeDiscrete(false, modOutput, GripperToOven);
      currentState = gripperDownOven;
    break;
    case gripperDownOven:
      P1.writeDiscrete(true, modOutput, gripperLower);
      delay(2000);
      P1.writeDiscrete(true, modOutput, gripperVacuum);
      P1.writeDiscrete(false, modOutput, gripperLower);
      currentState = suctionGripperToTurntable;
    break;
    case suctionGripperToTurntable:
      while (!P1.readDiscrete(modInput, GripperTurntableSwitch)) {
        P1.writeDiscrete(true, modOutput, GripperToTurntable);
      }
      P1.writeDiscrete(false, modOutput, GripperToTurntable);
      currentState = gripperDownTurntable;
    break;
    case gripperDownTurntable:
      P1.writeDiscrete(true, modOutput, gripperLower);
      P1.writeDiscrete(false, modOutput, gripperVacuum);
      delay(500);
      P1.writeDiscrete(false, modOutput, gripperLower);
      delay(500);
      currentState = turntableToSaw;
    break;
    case turntableToSaw:
      while (!P1.readDiscrete(modInput, turntableSawSwitch)) {
        P1.writeDiscrete(true, modOutput, turntableCW);
      }
      P1.writeDiscrete(false, modOutput, turntableCW);
      currentState = sawing;
    break;
    case sawing:
      time = 0;
      while (time < sawTime) {
        P1.writeDiscrete(true, modOutput, sawMotor);
        time++;
        delay(100);
      }
      P1.writeDiscrete(false, modOutput, sawMotor);
      currentState = turntableToConveyor;
    break;
    case turntableToConveyor:
      while (!P1.readDiscrete(modInput, turntableConveyorSwitch)) {
        P1.writeDiscrete(true, modOutput, turntableCW);
      }
      P1.writeDiscrete(false, modOutput, turntableCW);
      currentState = ejectObject;
    break;
    case ejectObject:
      P1.writeDiscrete(true, modOutput, ejectPiston);
      delay(1000);
      P1.writeDiscrete(false, modOutput, ejectPiston);
      currentState = conveyorBelt;
    break;
    case conveyorBelt:
      while (P1.readDiscrete(modInput, endLightBarrier)) {
        P1.writeDiscrete(true, modOutput, conveyorBeltMotor);
      }
      delay(1000);
      P1.writeDiscrete(false, modOutput, conveyorBeltMotor);
      currentState = waiting;
    break;
  }
}