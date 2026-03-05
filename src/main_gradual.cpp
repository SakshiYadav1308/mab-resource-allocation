#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include "../include/mab_agent.hpp"

int main() {
    std::cout << "--- Starting Gradual Shift Simulation ---" << std::endl;

    std::ifstream dataset("../data/gradual_logs.csv");
    std::ofstream outfile("../data/gradual_results.csv");
    outfile << "Step,EpsilonGreedy,UCB1,ThompsonSampling\n";

    std::string line;
    std::getline(dataset, line); 

    int num_servers = 3;
    EpsilonGreedy agent_eps(num_servers, 0.1); 
    UCB1 agent_ucb(num_servers, 2.0);          
    ThompsonSampling agent_ts(num_servers);    

    double score_eps = 0, score_ucb = 0, score_ts = 0;
    int step = 0;

    while (std::getline(dataset, line)) {
        std::stringstream ss(line);
        std::string value;
        std::vector<double> real_rewards;
        std::getline(ss, value, ','); 

        while (std::getline(ss, value, ',')) real_rewards.push_back(std::stod(value));

        int choice_eps = agent_eps.select_action();
        double reward_eps = real_rewards[choice_eps];
        agent_eps.update_reward(choice_eps, reward_eps);
        score_eps += reward_eps;

        int choice_ucb = agent_ucb.select_action();
        double reward_ucb = real_rewards[choice_ucb];
        agent_ucb.update_reward(choice_ucb, reward_ucb);
        score_ucb += reward_ucb;

        int choice_ts = agent_ts.select_action();
        double reward_ts = real_rewards[choice_ts];
        agent_ts.update_reward(choice_ts, reward_ts);
        score_ts += reward_ts;

        outfile << step << "," << score_eps << "," << score_ucb << "," << score_ts << "\n";
        step++;
    }

    dataset.close();
    outfile.close();
    std::cout << "Epsilon: " << score_eps << " | UCB: " << score_ucb << " | Thompson: " << score_ts << std::endl;
    return 0;
}