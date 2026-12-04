/*----------------------------------------------------------------------------*/
/*                                                                            */
/*    Module:       main.cpp                                                  */
/*    Author:       Rajveer                                                     */
/*    Created:      11/4/2026, 7:03:22 PM                                     */
/*    Description:  V5 project                                                */
/*                                                                            */
/*----------------------------------------------------------------------------*/

#include "vex.h"
#include <cmath>

using namespace vex;

// A global instance of competition
competition Competition;

// define your global instances of motors and other devices here
// All driveTrainMotors
motor DriveFrontLeft = motor(PORT9, ratio6_1, true);
motor DriveFrontRight = motor(PORT3, ratio6_1, false);
motor DriveBackLeft = motor(PORT6, ratio6_1, true);
motor DriveBackRight = motor(PORT4, ratio6_1, false);
motor test = motor(PORT16, ratio18_1, true);
// DriveTrain MotorGroups
motor_group driveLeft = motor_group(DriveBackLeft, DriveFrontLeft);
motor_group driveRight = motor_group(DriveBackRight, DriveFrontRight);
controller Controller1 = controller(primary);
//claw
motor clawmotor = motor (PORT5,ratio18_1,false);
// lift
motor leflift = motor(PORT6,ratio18_1,false);
motor rightLift = motor(PORT7,ratio18_1,true);
motor_group liftmotors = motor_group(leflift,rightLift);

inertial inertial1 = inertial(PORT17);

brain Brain;


const double wheelDiameter = 3.25;
const double GearRatio = 1.25;
const double DriveSpeed = 50;
const double turnSpeed = 40;


void drive (double inches, int speedPct = DriveSpeed)
{
  double wheelCircumfrence = wheelDiameter * M_PI ; 
  double MotorDegrees =(inches/wheelCircumfrence) * 360 * GearRatio;
  
  driveLeft.setVelocity(speedPct,percent);
  driveRight.setVelocity(speedPct,percent);

  driveLeft.spinFor(fwd,MotorDegrees,deg,false);
  driveRight.spinFor(fwd,MotorDegrees,deg, true);

  driveLeft.stop(brake);
  driveRight.stop(brake);
}

void turn (double deg , int speedPct = turnSpeed)
{
  
  driveLeft.setVelocity(speedPct, percent);
  driveRight.setVelocity(speedPct, percent);

  // Spin direction based on target
  if (deg > 0) 
  {
    driveLeft.spin(forward);
    driveRight.spin(reverse);
  } 
  else 
  {
    driveLeft.spin(reverse);
    driveRight.spin(forward);
  }

 
  while (true) 
  {
    double currentPos = inertial1.rotation(degrees);
    
    
    double error = deg - currentPos;
    while (error > 180)  error -= 360;
    while (error < -180) error += 360;

    // Stop if we are within 2 degrees of the target
    if (std::abs(error) < 2.0)
    {
    driveLeft.stop(brake);
    driveRight.stop(brake);
    break;
    }

    
    wait(20, msec);
  }
  
  
}

void claw(bool closed, double Clawsec)
{
  if (closed)
  {
   clawmotor.spinFor(fwd,Clawsec,seconds);
  }
  if (!closed)
  {
   clawmotor.spinFor(reverse,Clawsec,seconds);
  }
}
void lift(bool Up ,double LiftSec)
{
 if (Up)
 {
  liftmotors.spinFor(fwd,LiftSec,seconds);
 }
 if (!Up)
 {
  liftmotors.spinFor(reverse,LiftSec, sec);
 }
}
/*---------------------------------------------------------------------------*/
/*                          Pre-Autonomous Functions                         */
/*                                                                           */
/*  You may want to perform some actions before the competition starts.      */
/*  Do them in the following function.  You must return from this function   */
/*  or the autonomous and usercontrol tasks will not be started.  This       */
/*  function is only called once after the V5 has been powered on and        */
/*  not every time that the robot is disabled.                               */
/*---------------------------------------------------------------------------*/

void pre_auton(void) {

  // All activities that occur before the competition starts
  // Example: clearing encoders, setting servo positions, ...
  inertial1.calibrate();
  while (inertial1.isCalibrating())
  {
    wait(20, msec);
  }
  
}

/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                              Autonomous Task                              */
/*                                                                           */
/*  This task is used to control your robot during the autonomous phase of   */
/*  a VEX Competition.                                                      */
/*                                                                           */
/*  You must modify the code to add your own robot specific commands here.   */
/*---------------------------------------------------------------------------*/

void autonomous(void) {
  //Auto Test 
  drive(10); 
  claw(true,5);
  wait(1, sec);
  turn(90);
  turn(90);
  turn(-180);
  wait(1, sec);
  lift(true,2);
  wait(1, sec);
  drive (-5);
  lift(false,2);
  claw(false,2);
   wait(1, sec);
  drive(-5);
  claw(true,1);
  
  
}

/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                              User Control Task                            */
/*                                                                           */
/*  This task is used to control your robot during the user control phase of */
/*  a VEX Competition.                                                       */
/*                                                                           */
/*  You must modify the code to add your own robot specific commands here.   */
/*---------------------------------------------------------------------------*/




void usercontrol(void) {
  // User control code here, inside the loop
  while (1) {
  float throttle = Controller1.Axis3.value();
  if (throttle < 5 && throttle > -5)
  {
   throttle = 0;
   
  }
 float turn = Controller1.Axis1.value();
  if (turn < 5 && turn > -5)
  {
   turn = 0;
  }
  if (Controller1.ButtonL2.pressing())
  {
    throttle = throttle/2;
    turn = turn/2;
  }
float leftPow = throttle + turn ;
float RightPow = throttle - turn;


    driveLeft.spin(fwd,leftPow,percent);
    driveRight.spin(fwd,RightPow,percent);
    // break the drivetrain so 
   if (leftPow == 0)
   {
    driveLeft.stop(brake);

   }
   if (RightPow == 0)
   {
    driveRight.stop(brake);
   }
   // Claw code 
    if (Controller1.ButtonL1.pressing())
  {
    clawmotor.spin(fwd,100,percent);
  }
  else if (Controller1.ButtonL2.pressing())
  {
    clawmotor.spin(reverse,100,percent);
  }
  else
  {
    clawmotor.stop(hold);
  }

  //lift
   if (Controller1.ButtonR1.pressing())
  {
    liftmotors.spin(fwd,100,percent); 
   // if(liftmotors.position(degrees) >= 920)
    //{
      //liftmotors.stop(hold);
    //}
   
  }
  else if (Controller1.ButtonR2.pressing())
  {
    liftmotors.spin(reverse,100 , percent); 
    //if(liftmotors.position(degrees) <= -2)
    //{
      //liftmotors.stop(hold);
    //}
  }
  else
  {
    liftmotors.stop(hold);
  }
  // LIFT HARDSTOP
   
  
    wait(20, msec); // Sleep the task for a short amount of time to
                    // prevent wasted resources.
  }
  
}

//
// Main will set up the competition functions and callbacks.
//
int main() {
  // Set up callbacks for autonomous and driver control periods.
  Competition.autonomous(autonomous);
  Competition.drivercontrol(usercontrol);

  // Run the pre-autonomous function.
  pre_auton();

  // Prevent main from exiting with an infinite loop.
  while (true) {
    wait(100, msec);
  }
}
