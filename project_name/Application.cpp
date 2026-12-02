/*********************************************************************
 * @file  Apllication.cpp
 * @author <mettre l'adresse mail ou nom prenom>
 * @brief Fichier source de l'application
 *********************************************************************/
// methods and main

#include "SmartParking.h"


HardwareComponent::HardwareComponent(std::string name) { // Constructor of the abstract parent class.
    this->name = name;
}

HardwareComponent::~HardwareComponent() { // Destructor of the abstract parent class.
}

//functions
//ultrasound
DistanceSensor :: DistanceSensor(std::string name)
	: HardwareComponent(name), distance(50.0){    
		
}
void DistanceSensor::initialize() {
}

void DistanceSensor::update() {
}
	double DistanceSensor::readDistance(){
		return distance; 
		
	}
DistanceSensor::~DistanceSensor() {
}
	
	

//buzzer
Buzzer :: Buzzer(std::string name)
	:HardwareComponent(name), beepInterval(0), isBeeping(false){
		
}
void Buzzer::initialize() {
}

void Buzzer::update() {
}

void Buzzer::startBeeping(){
	isBeeping = true; 
}
void Buzzer::stopBeeping(){
	isBeeping = false;
	beepInterval = 0;
}
void Buzzer::setBeepInterval(double distance){
	beepInterval = distance * 10;
}
Buzzer::~Buzzer() {
}


//LED
LED :: LED (std::string name)
	: HardwareComponent(name), isOn(true) {
}

void LED::initialize() {
}

void LED::update() {
}
void LED:: setStatus(bool status){
	isOn = status;
}
bool LED::getStatus(){
	return isOn;
}
LED::~LED() {
}


//LCD
LCD :: LCD (std:: string name)
	: HardwareComponent(name), batteryLevel(0) {
	}
void LCD::initialize() {
}

void LCD::update() {
}

	
void LCD::displayBatteryLevel(int level){
	batteryLevel = level; 
}

LCD::~LCD() {
}

//rotatory encoder
RotaryEncoder :: RotaryEncoder(std::string name)
	:HardwareComponent(name),  rotation(0){
	}
void RotaryEncoder::initialize() {
}

void RotaryEncoder::update() {
}
int RotaryEncoder::readRotation(){
	return rotation; 
}

RotaryEncoder::~RotaryEncoder() {
}

//vehicle
Vehicle :: Vehicle(int battery)
		:batteryLevel(battery){
	}
	
int Vehicle::getBatteryLevel(){
	return batteryLevel;
}

void Vehicle :: setBatteryLevel (int battery){
	batteryLevel = battery;
}

void Vehicle::increaseBatteryLevel (int amount){
	batteryLevel += amount;
}
Vehicle::~Vehicle() {
}


//parking space
ParkingSpace :: ParkingSpace()
			:isOccupied (false){
}
void ParkingSpace :: setStatus (bool occupied){
	isOccupied = occupied;
}
bool ParkingSpace :: getStatus (){
	return isOccupied;
}
ParkingSpace::~ParkingSpace() {
}

//charging station
ChargingStation :: ChargingStation ()
	:isCharging(false){
}
	
void ChargingStation::setChargingStatus(bool charging){
		isCharging = charging;
}

void ChargingStation::updateCharging(int rotation, Vehicle& vehicle){
	if (rotation > 0 && isCharging) {
        vehicle.increaseBatteryLevel(rotation);

        if (vehicle.getBatteryLevel() >= 100) {
            vehicle.setBatteryLevel(100);
            setChargingStatus(false);
        }
    }
}
bool ChargingStation::getChargingStatus(){
	return isCharging;
}
ChargingStation::~ChargingStation() {
}


//Parking manager
ParkingManager::ParkingManager(
    DistanceSensor& sensor,
    Buzzer& buzzer,
    LED& led,
    LCD& lcd,
    RotaryEncoder& encoder,
    ParkingSpace& parkingSpace,
    Vehicle& vehicle,
    ChargingStation& chargingStation
)
    : sensor(sensor),
      buzzer(buzzer),
      led(led),
      lcd(lcd),
      encoder(encoder),
      parkingSpace(parkingSpace),
      vehicle(vehicle),
      chargingStation(chargingStation) {
}
void ParkingManager::manageParking(){
	 // If the parking space is free, check for an approaching car.
    if (!parkingSpace.getStatus()) {
        manageApproach();
    }

    // If the car is parked and charging, manage charging.
    else if (chargingStation.getChargingStatus()) {
        manageCharging();
    }

    // If the car is parked but charging has finished, check for departure.
    else {
        manageDeparture();
    }
}	
void ParkingManager::manageApproach(){
	// If the parking space is already occupied, do nothing.
    if (parkingSpace.getStatus()) {
        return;
    }

    // Update the distance sensor and read the measured distance.
    sensor.update();
    double distance = sensor.readDistance();

    // If the car reaches the parking threshold (5 cm).
    if (distance > 0 && distance <= 5) { //5 cm cuz it's a maqueta 

        
        buzzer.stopBeeping();        
        parkingSpace.setStatus(true); //Marked as ocupied
        led.setStatus(false);
        led.update();
		chargingStation.setChargingStatus(true); // Start charging.
    }

    // If the car is approaching (between 5 and 50 cm).
    else if (distance > 5 && distance <= 50) {

        // Start the buzzer.
        buzzer.startBeeping();

        // Make the beeping faster as the car gets closer.
        buzzer.setBeepInterval(distance);

        // Update the buzzer.
        buzzer.update();
    }

    // If there is no car in the detection range.
    else {
        buzzer.stopBeeping();
        buzzer.update();
    }
}	
void ParkingManager::manageCharging(){
	// Update the rotary encoder.
    encoder.update();

    // Read the encoder rotation.
    int rotation = encoder.readRotation();

    // Update the vehicle battery.
    chargingStation.updateCharging(rotation, vehicle);

    // Update the battery percentage on the LCD.
    lcd.displayBatteryLevel(vehicle.getBatteryLevel());
    lcd.update();
}


void ParkingManager::manageDeparture(){
	 // Gets previous measured distance.
    static double previousDistance = 5.0;

    // Update the distance sensor.
    sensor.update();

    // Read the current distance.
    double distance = sensor.readDistance();

    // If the car has completely left.
    if (distance > 50) {

        // Stop the buzzer.
        buzzer.stopBeeping();
        buzzer.update();

        // Mark the parking space as free.
		
        parkingSpace.setStatus(false);

        // Turn ON the LED.
        led.setStatus(true);
        led.update();

        // Reset the previous distance for the next vehicle.
        previousDistance = 5.0;
		return;
    }

    // If the car is moving away.
    else if (distance > previousDistance && distance > 5) {

        // Start the buzzer.
        buzzer.startBeeping();

        // Make the beeping slower as the distance increases.
        buzzer.setBeepInterval(distance);

        // Update the buzzer.
        buzzer.update();
    }

    // If the car is not moving farther away.
    else {
        buzzer.stopBeeping();
        buzzer.update();
    }

    // Save the current distance for the next measurement.
    previousDistance = distance;
	
}
void ParkingManager::initializeSystem() {
	 // Initialize all hardware components
    sensor.initialize();
    buzzer.initialize();
    led.initialize();
    lcd.initialize();
    encoder.initialize();

    // Parking Status OFF
    parkingSpace.setStatus(false);

    // LED ON
    led.setStatus(true);

    // Buzzer OFF
    buzzer.stopBeeping();

    // Charging Status OFF
    chargingStation.setChargingStatus(false);

    // Initialize the vehicle battery at 0%
    vehicle.setBatteryLevel(0);
}
ParkingManager::~ParkingManager() {
}

