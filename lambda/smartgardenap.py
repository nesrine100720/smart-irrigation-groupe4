import json, boto3

table = boto3.resource('dynamodb', region_name='us-east-1').Table('soil_data')

def lambda_handler(event, context):
    items = table.scan()['Items']
    items.sort(key=lambda x: x['ts'])
    out = [{'time': int(i['ts']), 'soil_moisture': int(i['soil_moisture']),
            'valve': 1 if i.get('valve') == 'open' else 0} for i in items[-200:]]
    return {'statusCode': 200, 'headers': {'Content-Type': 'application/json'},
            'body': json.dumps(out)}
