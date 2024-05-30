void enableOneLed(int);

void enableMultipleLeds(uint8_t); 

void enableAllLeds ();

void lightUpOneLed(int); 

void lightUpMultipleLeds (uint8_t);

void lightUpAllLeds (); 

void lightDownOneLed(int); 

void lightDownMultipleLeds (uint8_t);

void lightDownAllLeds (); 

void lightToggleOneLed(int);

void lightToggleMultipleLeds(uint8_t leds);

void dimLed(int, int, int);   
   /* parameters: lednumber, 
       percentage, duration */ 

void fadeInLed(int, int);   
   /* parameters: lednumber, duration*/ 

void fadeOutLed(int, int);   
   /* parameters: lednumber, duration*/ 

void blipLed(int, int);
   /* parameters: lednumber, blips*/
void blipAllLeds(int);
   /* parameters:blips*/
void blipAllLedsLong(int);
void knightRiderLeds();