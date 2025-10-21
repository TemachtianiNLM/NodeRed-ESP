#pragma once

// 🛠️ Modo de depuración: se activa si build_type = debug en platformio.ini
#ifdef DEBUG_BUILD
  #define DEBUG(x)    Serial.print(x)
  #define DEBUGLN(x)  Serial.println(x)
#else
  #define DEBUG(x)
  #define DEBUGLN(x)
#endif

