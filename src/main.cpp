#include<iostream>
#include<vector>
#include<fstream>

#include "../include/mab_agent.hpp"
#include "../include/mab_environmnent.hpp"

int main(){
    std::cout<<"   Starting Chaos Mode MAB Simulation   "<<std::endl;
    std::vector<double>hidden_win_rates={0.1,0.5,0.8};

    BanditEnvironment env(hidden_win_rates,true);
    int num_servers=env.get_num_arms();

    EpsilonGreedy agent_eps(num_servers,0.1);
    UCB1 agent_ucb(num_servers,2.0);
    ThompsonSampling agent_ts(num_servers);

    double score_eps=0;
    double score_ucb=0;
    double score_ts=0;

    int total_requests=3000;

    std::ofstream outfile("../data/simulation_out.csv");

    outfile<< "Step,EpsilonGreedy,UCB1,ThompsonSampling\n";

    for(int step=0;step<total_requests;++step){

        int choice_eps=agent_eps.select_action();
        double reward_eps=env.pull_arm(choice_eps);
        agent_eps.update_reward(choice_eps,reward_eps);
        score_eps+=reward_eps;

        int choice_ucb=agent_ucb.select_action();
        double reward_ucb=env.pull_arm(choice_ucb);
        agent_ucb.update_reward(choice_ucb,reward_ucb);
        score_ucb+=reward_ucb;

        int choice_ts=agent_ts.select_action();
        double reward_ts=env.pull_arm(choice_ts);
        agent_ts.update_reward(choice_ts,reward_ts);
        score_ts+=reward_ts;

        outfile<<step<<","<<score_eps<<","<<score_ucb<<","<<score_ts<<"\n";
    }
    
    std::cout << "\nResults after " << total_requests << " requests:" << std::endl;
    std::cout << "-------------------------------------------------" << std::endl;
    std::cout << "Theoretical Max Score (If you only picked the 80% server): ~" <<(0.8*total_requests)<< std::endl;
    std::cout << "Epsilon-Greedy Score : " << score_eps << std::endl;
    std::cout << "UCB1 Score           : " << score_ucb << std::endl;
    std::cout << "Thompson Sampling    : " << score_ts << std::endl;
    std::cout << "-------------------------------------------------" << std::endl;
    std::cout<<"Simulation finished! Check the 'data' folder for simulation_out.csv"<<std::endl;
    return 0;
}