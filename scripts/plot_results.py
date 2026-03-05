import pandas as pd
import matplotlib.pyplot as plt

print("Loading simulation data...")

try:
    data=pd.read_csv('../data/simulation_out.csv')
except FileNotFoundError:
    print("Error: Could not find the CSV file. Make sure you are running this from the 'scripts'folder!")
    exit()

plt.figure(figsize=(10,6))

plt.plot(data['Step'],data['EpsilonGreedy'], label='Epsilon-Greedy (eps=0.1)', linewidth=2)
plt.plot(data['Step'],data['UCB1'],label='UCB1 (c=2.0)', linewidth=2)
plt.plot(data['Step'],data['ThompsonSampling'], label='Thompson Sampling',linewidth=2)

plt.axvline(x=1500,color='red',linestyle='--',label='Server Crash (Reward Shift)')

plt.title('Mutli-Armed Bandit Resource Allocation: Cumulative Reward', fontsize=14, fontweight='bold')
plt.xlabel('Number of Requests Handled (Steps)',fontsize=12)
plt.ylabel('Total Successful Requests (Score)', fontsize=12)
plt.legend(loc='upper left')
plt.grid(True,linestyle=':',alpha=0.7)

plt.tight_layout()
plt.savefig('../data/mab_results_graph.png', dpi=300)
print("Graph saved to data/mab_results_graph.png!")
plt.show()
