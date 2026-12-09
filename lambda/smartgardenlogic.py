import json, boto3

iot = boto3.client('iot-data', region_name='us-east-1')
THRESHOLD = 30   # seuil d'humidité (%)

def lambda_handler(event, context):
    moisture = int(event['soil_moisture'])
    valve = event.get('valve', 'close')
    command = 'open' if moisture < THRESHOLD else 'close'
    if command != valve:   # on ne publie que si l'état doit changer
        iot.publish(topic='maison/jardin/vanne/commande', qos=1,
                    payload=json.dumps({'valve': command}))
    return {'moisture': moisture, 'command': command}
