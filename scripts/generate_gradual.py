import pandas as pd
import numpy as np

print("Generating Gradual Server Degradation logs...")

total_requests = 10000

# Server 0: Steady baseline (50% success)
s0 = np.random.choice([1, 0], size=total_requests, p=[0.5, 0.5])

# Server 1: Starts at 90%, but slowly decays to 30% between steps 2000 and 8000
s1_probs = np.concatenate([
    np.full(2000, 0.90),
    np.linspace(0.90, 0.30, 6000), # The slow decay
    np.full(2000, 0.30)
])
s1 = np.random.binomial(1, s1_probs)

# Server 2: Starts at 20%, but slowly upgrades to 85% between steps 2000 and 8000
s2_probs = np.concatenate([
    np.full(2000, 0.20),
    np.linspace(0.20, 0.85, 6000), # The slow upgrade
    np.full(2000, 0.85)
])
s2 = np.random.binomial(1, s2_probs)

df = pd.DataFrame({'Request_ID': range(total_requests), 'Server_0': s0, 'Server_1': s1, 'Server_2': s2})
df.to_csv('../data/gradual_logs.csv', index=False)

print("Saved to data/gradual_logs.csv!")