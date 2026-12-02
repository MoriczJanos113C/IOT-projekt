Rövid leírás megtalálható a ReadMe-ben, felhasználói dokumentáció a részletesebb használathoz megtalálható.

Elindítás
Wokwi linkre kattintás, https://wokwi.com/projects/482111566809163777
majd,
Kattints a zöld ▶ Start the simulation gombra.
A Serial Monitorban (alul) ezt kell látnod:
WiFi kapcsolodva!
MQTT csatlakozas...kapcsolodva!
5 másodpercenként a hőmérséklet és a páratartalom.


A) Szenzoradatok küldése
  Nyisd meg a böngészőben: hivemq.com/demos/websocket-client
  Kattints a Connect gombra.
  Az Add New Topic Subscription résznél iratkozz fel erre: morjanmil/iot/#
  A Wokwi futása közben 5 másodpercenként megjelennek az értékek.
  A Wokwi-ban kattints a DHT22 szenzorra, és az előugró csúszkákkal állítsd a hőmérsékletet és a páratartalmat. Az új érték megjelenik a HiveMQ oldalon.



B) LED vezérlése
  A HiveMQ kliensben a Publish résznél a Topic legyen morjanmil/iot/led.
  A Message legyen ON, majd kattints a Publish gombra. A LED a Wokwi-ban kigyullad.
  Küldj OFF üzenetet, és a LED kialszik.
