#include "RobotCar.h"

class CarController{

  private:
  RobotCar car;
  PathFollower pathFollower;
  boll active;

  public:
  startCar() void;
  update() void;
  stopCar() void;


}