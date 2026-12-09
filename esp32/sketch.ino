#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>

const char* ssid     = "Wokwi-GUEST";
const char* password = "";

const char* mqtt_server = "a2vr4iz4io79lp-ats.iot.us-east-1.amazonaws.com";
const int   mqtt_port   = 8883;
const char* clientId    = "esp32-jardin";

const char* TOPIC_HUMIDITE = "maison/jardin/humidite";
const char* TOPIC_ETAT     = "maison/jardin/vanne/etat";
const char* TOPIC_COMMANDE = "maison/jardin/vanne/commande";

const int soilPin  = 34;
const int valvePin = 23;

const char* root_ca = R"EOF(
-----BEGIN CERTIFICATE-----
MIIDQTCCAimgAwIBAgITBmyfz5m/jAo54vB4ikPmljZbyjANBgkqhkiG9w0BAQsF
ADA5MQswCQYDVQQGEwJVUzEPMA0GA1UEChMGQW1hem9uMRkwFwYDVQQDExBBbWF6
b24gUm9vdCBDQSAxMB4XDTE1MDUyNjAwMDAwMFoXDTM4MDExNzAwMDAwMFowOTEL
MAkGA1UEBhMCVVMxDzANBgNVBAoTBkFtYXpvbjEZMBcGA1UEAxMQQW1hem9uIFJv
b3QgQ0EgMTCCASIwDQYJKoZIhvcNAQEBBQADggEPADCCAQoCggEBALJ4gHHKeNXj
ca9HgFB0fW7Y14h29Jlo91ghYPl0hAEvrAIthtOgQ3pOsqTQNroBvo3bSMgHFzZM
9O6II8c+6zf1tRn4SWiw3te5djgdYZ6k/oI2peVKVuRF4fn9tBb6dNqcmzU5L/qw
IFAGbHrQgLKm+a/sRxmPUDgH3KKHOVj4utWp+UhnMJbulHheb4mjUcAwhmahRWa6
VOujw5H5SNz/0egwLX0tdHA114gk957EWW67c4cX8jJGKLhD+rcdqsq08p8kDi1L
93FcXmn/6pUCyziKrlA4b9v7LWIbxcceVOF34GfID5yHI9Y/QCB/IIDEgEw+OyQm
jgSubJrIqg0CAwEAAaNCMEAwDwYDVR0TAQH/BAUwAwEB/zAOBgNVHQ8BAf8EBAMC
AYYwHQYDVR0OBBYEFIQYzIU07LwMlJQuCFmcx7IQTgoIMA0GCSqGSIb3DQEBCwUA
A4IBAQCY8jdaQZChGsV2USggNiMOruYou6r4lK5IpDB/G/wkjUu0yKGX9rbxenDI
U5PMCCjjmCXPI6T53iHTfIUJrU6adTrCC2qJeHZERxhlbI1Bjjt/msv0tadQ1wUs
N+gDS63pYaACbvXy8MWy7Vu33PqUXHeeE6V/Uq2V8viTO96LXFvKWlJbYK8U90vv
o/ufQJVtMVT8QtPHRh8jrdkPSHCa2XV4cdFyQzR1bldZwgJcJmApzyMZFo6IQ6XU
5MsI+yMRQ+hDKXJioaldXgjUkK642M4UwtBV8ob2xJNDd2ZhwLnoQdeXeGADbkpy
rqXRfboQnoZsG4q5WTP468SQvvG5
-----END CERTIFICATE-----
)EOF";

const char* device_cert = R"EOF(
-----BEGIN CERTIFICATE-----
MIIDWTCCAkGgAwIBAgIUTW2hQAfs3zXYmTDdsCywZ/PUI/gwDQYJKoZIhvcNAQEL
BQAwTTFLMEkGA1UECwxCQW1hem9uIFdlYiBTZXJ2aWNlcyBPPUFtYXpvbi5jb20g
SW5jLiBMPVNlYXR0bGUgU1Q9V2FzaGluZ3RvbiBDPVVTMB4XDTI2MTEyNjIwMzkx
MloXDTQ5MTIzMTIzNTk1OVowHjEcMBoGA1UEAwwTQVdTIElvVCBDZXJ0aWZpY2F0
ZTCCASIwDQYJKoZIhvcNAQEBBQADggEPADCCAQoCggEBALvwRczrPpW6q9Ygw86M
yUR9C9XW4eI+Yy30gFDZAAnXmsIMOuh3InrQk0VHreuEYhjIcwh26Gy9rdbAx9D/
Rd/RQTsGNtEILpY41hjMMBF8erjy07jSi+oLzs3/ZY+t4LG03a3RaP1gdzIXSfEU
HZUMY+SyNtHXz5wQimS1A6Fh94JxOxCreRpAV5UsK6M+6wBvOh4HxB8seDbDz1gW
yWrVSGjgWFIIrjrZ0oT/uCd3WOzVDNTgoWb32fuqu19Z8KRuROKOARS8vW0Hxd5X
7GDM8qZnXaUcJ8ZUvt8fYwARXSd4PO8PurRzP4tVKzOOToaV06T1oHMWyn+VL3Gr
Lk8CAwEAAaNgMF4wHwYDVR0jBBgwFoAU2YyHP1FtOrC/IpnaHT8VZsNhTqAwHQYD
VR0OBBYEFL8KmROqeEJYTU1jbfwzHpeMpiD0MAwGA1UdEwEB/wQCMAAwDgYDVR0P
AQH/BAQDAgeAMA0GCSqGSIb3DQEBCwUAA4IBAQBibca3RDomPMHWBmbDU0U11rHI
qk3xBaP2qVjFLaI+ZQHYDhzTNDXCgQQpvo1bcrvN5dqK+J9sRKbBBv76dthincM6
k4mgu75GwqWLzke955ZnmS4ViH+2hcXm/y4eODlF6ERWMNJhxFpI2honHVshf4OL
WOcKPod6XMnjxA/jiR4Fss5Yg7zASl6qlhkz2sIgmfPtM7N/JVWiIySO5xlIbfaJ
c/zQOk8s2E+XAHnfKVMJeL2ijaWjS95ZhI5pKG+C+68DSw+pu5NRdXa2Ac4jQkAR
XWw0EtlGW84yBW39CRlUFMHTCjMV/U/+07pOIB2so//+oKd8wJfWsPB4qOO6
-----END CERTIFICATE-----
)EOF";

const char* private_key = R"EOF(
-----BEGIN RSA PRIVATE KEY-----
MIIEpAIBAAKCAQEAu/BFzOs+lbqr1iDDzozJRH0L1dbh4j5jLfSAUNkACdeawgw6
6HcietCTRUet64RiGMhzCHbobL2t1sDH0P9F39FBOwY20QguljjWGMwwEXx6uPLT
uNKL6gvOzf9lj63gsbTdrdFo/WB3MhdJ8RQdlQxj5LI20dfPnBCKZLUDoWH3gnE7
EKt5GkBXlSwroz7rAG86HgfEHyx4NsPPWBbJatVIaOBYUgiuOtnShP+4J3dY7NUM
1OChZvfZ+6q7X1nwpG5E4o4BFLy9bQfF3lfsYMzypmddpRwnxlS+3x9jABFdJ3g8
7w+6tHM/i1UrM45OhpXTpPWgcxbKf5UvcasuTwIDAQABAoIBACpnfShOT9Gyy8DF
pch95Y+pczktgcvtba1ZxHX5cFPILOfpoIUBFGuHkiMImEpSlVuoJqRbR/f5GDcj
SjJy1o44hbJOpaGmafSFIHF56MKZRotiZrkF8IG/Zkr+fCjd/5u5BmeIn1rEIEDS
FmHpuv79S7C3MT1Jp1M8PC2a1hXcRHJstSAqS84YNOaV2oA02qi8XoYSNjglg83P
qLaXlm8NtPlw7Z4n9gtd7ieJhb5Kpw75U5B3jwjJeoq8dWiMJ4hW2SJfQLi61kEw
2gPh4TkO3peAaUbV3MWLvV7eOv8Mxx8RSFkKuPRC652rGu8X7TM69TT79FEDc4BZ
xTWTTAkCgYEA8RmUF5CyUyfGGPenSBXjRqJs2+aoU+d6/LYkGqyTR1vmSLvuXLiJ
plKfN8PjYeubFKQw27r3qux1PDyjsDCLG7w9COExWcQYUP6rVUNTG0FxALB6SwkS
/czDhOGbAlTplOKyBBQ6Te6Y0zZpfqwcIndPMZMc87SYJdby/RRy+l0CgYEAx42i
BjWXZwA0xQQQuHFo0bc8xqNAaMjG1GESjD2tj0YkBsVo1QafzMvsZRhEdl56g6dr
sRicBHGaS0QFrGoBx+5vf9CIsekalOhBsEA73mtpUQRmNk26m0ujE8D3AYx/taSg
a/SpqLEUk/eX/f+QA4dEIexuZ8n6FvoD1F5aeJsCgYEArHXOf/jKBj96LVvhNegq
NdlzouzgVXxMdj5Xnxj5FN9A36BGhd6e3/FT4NDncqDUwrQcGuEnzgTsa1U5BYwD
xaglxJdI9NwXRMCWkBvjc6ihC4wxPkFUa2WwKfozJjzVBOIP0mkht6NHgDX4ylqU
mXbcmCqSWCVDfDXAhJW/FSUCgYBfQ/9gxX7lHlUS5TDyTLoEvFyYW+Fo5Mj/JOSM
7PkJmCuky+OTJ1lslMHjNWWhuNL2PRwNbLk26eEGI5At0mHNR8gVFcHcZXNaOVL6
yH+MXGznz5jYPd1jPAW7bXi+VYu2dMRdJW1Falxvk1kNWk8vUAk3xL6kb+kjxPHF
FdJNFwKBgQDP+5qC3YuakhPapSyWTapsL8RT18p+++SQjRd0zllfhUmd5n02YsYn
uuxpQEeq51Q64hKBiBAOuAIarNhul12Ms5K7ccmnX/9sONSCorNjAIGAmVSS9urC
ZS8GQVPXTUy9WVIBvcvvRKiFGwCeo3erAXz0mcj3bbqkOM9fhecQhA==
-----END RSA PRIVATE KEY-----
)EOF";

WiFiClientSecure net;
PubSubClient client(net);

String valveState = "close";
unsigned long lastSend = 0;

void setValve(bool open) {
  digitalWrite(valvePin, open ? HIGH : LOW);
  valveState = open ? "open" : "close";
  String msg = "{\"device\":\"esp32-jardin\",\"valve\":\"" + valveState + "\"}";
  client.publish(TOPIC_ETAT, msg.c_str());
  Serial.println("Valve: " + valveState);
}

void callback(char* topic, byte* payload, unsigned int length) {
  String msg;
  for (unsigned int i = 0; i < length; i++) msg += (char)payload[i];
  Serial.println("Commande recue: " + msg);
  if (msg.indexOf("open") >= 0)       setValve(true);
  else if (msg.indexOf("close") >= 0) setValve(false);
}

void connectWiFi() {
  Serial.print("Connexion WiFi");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" OK");
}

void connectMQTT() {
  while (!client.connected()) {
    Serial.print("Connexion AWS IoT...");
    if (client.connect(clientId)) {
      Serial.println(" OK");
      client.subscribe(TOPIC_COMMANDE);
    } else {
      Serial.print(" echec, rc=");
      Serial.println(client.state());
      delay(3000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(valvePin, OUTPUT);
  connectWiFi();

  net.setCACert(root_ca);
  net.setCertificate(device_cert);
  net.setPrivateKey(private_key);

  client.setKeepAlive(60);      
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
  client.setBufferSize(512);
}

void loop() {
  if (!client.connected()) connectMQTT();
  client.loop();

  if (millis() - lastSend > 5000) {
    lastSend = millis();
    int sensorValue = analogRead(soilPin);
    int humidity = constrain(map(sensorValue, 0, 4095, 0, 100), 0, 100);

    String payload = "{\"device\":\"esp32-jardin\",\"soil_moisture\":" +
                     String(humidity) + ",\"valve\":\"" + valveState + "\"}";
    client.publish(TOPIC_HUMIDITE, payload.c_str());
    Serial.println(payload);
  }
}
