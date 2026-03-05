#ifndef MAB_ENVIRONMENT_HPP
#define MAB_ENVIRONMENT_HPP

#include<vector>
#include<random>
#include<iostream>

class BanditEnvironment{
private:
    std::vector<double> true_probabilities;
    bool is_non_stationary;
    int total_pulls;
    std::mt19937 rng;
    std:: uniform_real_distribution<double>dist;

public:
    BanditEnvironment(std::vector<double> probabilities,bool non_stationary=false):
    true_probabilities(probabilities),is_non_stationary(non_stationary),total_pulls(0),rng(std::random_device{}()),dist(0.0,1.0){}

    double pull_arm(int arm_index){
        total_pulls++;
        if(is_non_stationary && total_pulls==1500){
            double temp=true_probabilities[0];
            true_probabilities[0]=true_probabilities[2];
            true_probabilities[2]=temp;
        }
        if(arm_index<0 || arm_index>=true_probabilities.size()){
            return 0.0;
        }
        if(dist(rng)<true_probabilities[arm_index]){
            return 1.0;
        }else{
            return 0.0;
        }
    }

    int get_num_arms(){
        return true_probabilities.size();
    }
};
#endif