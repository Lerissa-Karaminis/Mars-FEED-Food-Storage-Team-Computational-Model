#include <cmath>
#include <fstream>
#include <iostream>
#include <random>
#include <vector>

int main ()
{
    //Mission and Simulation Parameters
	constexpr int N_ITERATIONS = 10000; //Number of iterations
    constexpr int MISSION_YEARS = 5;	//Duratino of mission
    constexpr int TOTAL_DAYS = MISSION_YEARS * 365; //Duation in days
    constexpr int TIMESTEP_DAYS = 30;	//Time gap considered

	//Kinetic Parameters
    constexpr double E_A = 75000;	//Activation energy, research derived
    constexpr double R = 8.314;		//Universal Gas Const
    constexpr double T_REF = 293.15;//Reference temperature at 20C
    constexpr double K_REF = 0.0002;//Baseline 1st order reaction rate at reference
    
    //Input distributions of parameters used in simulation sampling
	constexpr double TEMP_MU = 295.15;	//mean temp in K
    constexpr double TEMP_SIGMA = 2.5;	//standard deviation of K
    constexpr double RAD_LAMBDA = 0.15;	//Mean radiation hits per step
    constexpr double RAD_DAMAGE_FACTOR = 0.001;

    std::random_device rd;
    std::mt19937_64 rng(rd());
    std::normal_distribution<double> temp_dist(TEMP_MU, TEMP_SIGMA);
    std::poisson_distribution<int> rad_dist(RAD_LAMBDA);
    
    std::vector<double> final_nutrient_levels(N_ITERATIONS,0.0);

    //Monte Carlo Executino Loop
	double sum = 0.0;
    for (int i=0; i <N_ITERATIONS; ++i) 
    {
        double current_nutrient = 100.0;

        for (int day=0;day <TOTAL_DAYS; day += TIMESTEP_DAYS)
        {
            double T_current = temp_dist(rng);
            int rad_hits = rad_dist(rng);

            if (rad_hits < 0 )
            {
                rad_hits = 0;
            }

            double k_T = K_REF *std::exp(-(E_A / R) * ((1.0 / T_current) - (1.0 / T_REF)));
            double thermal_loss = k_T *current_nutrient *static_cast<double>(TIMESTEP_DAYS);
            double rad_loss = static_cast<double>(rad_hits) * RAD_DAMAGE_FACTOR * current_nutrient;

            current_nutrient -=(thermal_loss+rad_loss);

            if (current_nutrient<0)
            {
                current_nutrient = 0;
                break;
            }
        }

        final_nutrient_levels[i] = current_nutrient;
        sum+=current_nutrient;
        
    }

	//Summary Export for Analysis
    const double mean_val = sum / static_cast<double>(N_ITERATIONS);
    std::cout   <<"completed " << N_ITERATIONS <<" iterations. Mean remaining nutrient: " << mean_val << "%\n";
    std::ofstream out_file("final_nutrient_level.csv");
    if (!out_file)
    {
        std::cerr << "Error: Could not open final_nutrient_levels.csv for writing.\n";
        return 1;
    }
    out_file << "remaining_nutrient_pct\n";
    for  (double val : final_nutrient_levels) {
        out_file << val << '\n';
    }

    std::cout << "Saved results to final_nutrient_levels.csv\n";
    return 0;
}