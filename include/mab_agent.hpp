#ifndef MAB_AGENT_H
#define MAB_AGENT_H

#include<vector>
#include<cmath>
#include<random>
#include<windows.h>

class WinLockGuard{
    CRITICAL_SECTION *cs;
public:
    WinLockGuard(CRITICAL_SECTION * crit_sec):cs(crit_sec){
        EnterCriticalSection(cs);
    }
    ~WinLockGuard(){
        LeaveCriticalSection(cs);
    }
};

class Agent{
protected:
    int num_arms;
    std::vector<int>pull_counts;
    std::vector<double>q_values;

    mutable CRITICAL_SECTION agent_cs;

    
public:
    Agent(int arms):num_arms(arms),pull_counts(arms,0),q_values(arms,0.0){
        InitializeCriticalSection(&agent_cs);
    }
    virtual ~Agent(){
        DeleteCriticalSection(&agent_cs);
    }
    int get_total_pulls() const{
        int total=0;
        for(int count:pull_counts){
            total+=count;
        }
        return total;
    }

    virtual int select_action()=0;

    virtual void update_reward(int chosen_arm,double reward){

        WinLockGuard lock(&agent_cs);
        pull_counts[chosen_arm]++;
        int n=pull_counts[chosen_arm];
        double current_q=q_values[chosen_arm];

        q_values[chosen_arm]=current_q+(1.0/n)*(reward-current_q);
    }
};

class EpsilonGreedy: public Agent{
private:
    double epsilon;
    std::mt19937 rng;
    std::uniform_real_distribution<double>dist;
public:
    EpsilonGreedy(int arms,double eps):Agent(arms),epsilon(eps),rng(std::random_device{}()),dist(0.0,1.0){}

    int select_action() override{
        WinLockGuard lock(&agent_cs);
        if(dist(rng)<epsilon){
            std:: uniform_int_distribution<int>arm_dist(0,num_arms-1);
            return arm_dist(rng);
        }else{
            int best_arm=0;
            for(int i=1;i<num_arms;++i){
                if(q_values[i]>q_values[best_arm]){
                    best_arm=i;
                }
            }
            return best_arm;
        }
    }
};

class UCB1: public Agent{
private:
    double c;
    int total_steps;
public:
    UCB1(int arms,double exploration_param=2.0): Agent(arms),c(exploration_param), total_steps(0){}

    int select_action() override{
        WinLockGuard lock(&agent_cs);
        total_steps++;

        int best_arm=0;
        double max_ucb= -1e9;

        for(int i=0;i<num_arms;++i){
            if(pull_counts[i]==0)return i;

            double exploitation=q_values[i];
            double exploration=c*std::sqrt(std::log(total_steps)/pull_counts[i]);
            double ucb_value=exploitation+exploration;

            if(ucb_value>max_ucb){
                max_ucb=ucb_value;
                best_arm=i;
            }
        }
        return best_arm;
    }
};
class ThompsonSampling: public Agent{
private:
    std::vector<double>alpha;
    std::vector<double>beta;
    std::mt19937 rng;

    double sample_beta(double a,double b){
        std::gamma_distribution<double> gamma_a(a,1.0);
        std::gamma_distribution<double>gamma_b(b,1.0);

        double x=gamma_a(rng);
        double y=gamma_b(rng);
        if(x+y==0)return 0.0;
        return x/(x+y);
    }
public:
    ThompsonSampling(int arms): Agent(arms),alpha(arms,1.0),beta(arms,1.0),rng(std::random_device{}()){}

    int select_action() override{

        WinLockGuard lock(&agent_cs);
        int best_arm=0;
        double max_sample= -1.0;

        for(int i=0;i<num_arms;++i){
            double current_sample=sample_beta(alpha[i],beta[i]);

            if(current_sample>max_sample){
                max_sample=current_sample;
                best_arm=i;
            }
        }
        return best_arm;
    }

    void update_reward(int chosen_arm,double reward) override{
        
        WinLockGuard lock(&agent_cs);
        pull_counts[chosen_arm]++;
        int n=pull_counts[chosen_arm];
        double current_q=q_values[chosen_arm];
        q_values[chosen_arm]=current_q+(1.0/n)*(reward-current_q);
    }

};
#endif
