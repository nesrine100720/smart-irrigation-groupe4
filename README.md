# Smart Irrigation – Groupe 4 (Smart Garden Management)

Projet Cloud & IoT : arrosage automatique simulé avec ESP32 (Wokwi), Packet Tracer, AWS IoT Core et Grafana.

**Principe :** un potentiomètre simule la sonde d'humidité du sol (GPIO34) et une LED simule l'électrovanne (GPIO23).
L'ESP32 publie l'humidité toutes les 5 s en MQTT/TLS vers AWS IoT Core. Une Lambda compare la mesure au seuil de 30 %
et renvoie `{"valve":"open"}` ou `{"valve":"close"}` sur un topic de commande.

## Contenu
| Fichier | Rôle |
|---|---|
| `esp32/sketch.ino` | Firmware ESP32 (Wokwi / Arduino), sans le certificat de l'appareil ni la clé privée |
| `esp32/diagram.json` | Schéma de câblage Wokwi (ESP32, potentiomètre, LED, résistance) |
| `lambda/smartgardenlogic.py` | Lambda de décision (seuil 30 %) |
| `lambda/smartgardenap.py` | Lambda API : lit DynamoDB et renvoie du JSON pour Grafana |

## Architecture
ESP32 → MQTT/TLS (8883) → AWS IoT Core → règle `SaveSoilData` → {DynamoDB `soil_data`, S3, Lambda `SmartGardenLogic`}
→ commande `maison/jardin/vanne/commande` → ESP32.
DynamoDB → Lambda `SmartGardenAP` (Function URL) → Grafana Cloud.

## Topics MQTT
- `maison/jardin/humidite` : mesures
- `maison/jardin/vanne/etat` : état de la vanne
- `maison/jardin/vanne/commande` : commandes open/close

## Remarques
- Le certificat de l'appareil et la clé privée AWS IoT ne sont **pas** publiés (secrets). Seule l'Amazon Root CA 1 (publique) figure dans le sketch.
- Wokwi : créer un projet ESP32, coller `sketch.ino` et `diagram.json`, ajouter la bibliothèque PubSubClient, puis renseigner ses propres certificats.
- Timestream et Managed Grafana étant bloqués dans AWS Academy Learner Lab, nous avons utilisé DynamoDB et Grafana Cloud.
