import pandas as pd
import numpy as np

print("Generating historical AWS server logs...")

total_requests=10000

# server 0: AWS US-East (consistently mediocre,~60% success)
aws_us=np.random.choice([1,0],size=total_requests,p=[0.6,0.4])
#server 1:AWS EU-West (Starts amazing at 95%, but experiences a massive crash at request 4000)
aws_eu=np.random.choice([1,0],size=total_requests,p=[0.95,0.05])
aws_eu[4000:8000]=np.random.choice([1,0],size=4000,p=[0.05,0.95])

#server 2:AWS AP-South (Starts terrible at 20%,gets upgraded at request 6000 to 85%)
aws_ap=np.random.choice([1,0],size=total_requests,p=[0.2,0.8])
aws_ap[6000:]=np.random.choice([1,0],size=4000,p=[0.85,0.15])

df=pd.DataFrame({
    'Request_ID': range(total_requests),
    'AWS_US_East':aws_us,
    'AWS_EU_West':aws_eu,
    'AWS_AP_South':aws_ap
})

df.to_csv('../data/server_logs.csv',index=False)

print("Dataset created! Saved to data/server_logs.csv")

print("Total rows:",len(df))
