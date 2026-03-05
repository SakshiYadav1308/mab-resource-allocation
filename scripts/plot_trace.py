import pandas as pd
import matplotlib.pyplot as plt

print("Loading trace-driven simulation data...")

data = pd.read_csv('../data/trace_results.csv')

plt.figure(figsize=(12, 7))

# Plot the scores
plt.plot(data['Step'], data['EpsilonGreedy'], label='Epsilon-Greedy', linewidth=2, color='orange')
plt.plot(data['Step'], data['UCB1'], label='UCB1 (c=2.0)', linewidth=2, color='blue')
plt.plot(data['Step'], data['ThompsonSampling'], label='Thompson Sampling', linewidth=2, color='green')

# Draw the real-world events
plt.axvline(x=4000, color='red', linestyle='--', linewidth=2, label='EU-West Crash (Step 4k)')
plt.axvline(x=6000, color='purple', linestyle='--', linewidth=2, label='AP-South Upgrade (Step 6k)')

# Formatting
plt.title('Trace-Driven MAB: Live Server Routing (10,000 Requests)', fontsize=15, fontweight='bold')
plt.xlabel('Number of Real-World Requests Processed', fontsize=12)
plt.ylabel('Total Successful Connections', fontsize=12)
plt.legend(loc='upper left')
plt.grid(True, linestyle=':', alpha=0.7)

plt.tight_layout()
plt.savefig('../data/trace_graph.png', dpi=300)
print("Graph saved to data/trace_graph.png! Look at those curves!")
plt.show()