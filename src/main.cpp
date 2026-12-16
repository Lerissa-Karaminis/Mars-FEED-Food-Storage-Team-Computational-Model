#include <cmath>
#include <fstream>
#include <iostream>
#include <random>
#include <vector>
#include <string>

struct Nutrient 
	{
		std::string name;
		double ea_j_mol;          // Activation energy (J/mol)
    	double k_ref_per_day;     // Reference 1st-order rate at t_ref_k (1/day)
    	double t_ref_k;           // Reference temperature (K)
    	double rad_damage_factor; // Fractional loss per radiation hit in step
		std::vector<double> final_level_pct;
	};

int main ()
{
    //Mission and Simulation Parameters
	constexpr int N_ITERATIONS = 10000; //Number of iterations
    constexpr int MISSION_YEARS = 5;	//Duratino of mission
    constexpr int TOTAL_DAYS = MISSION_YEARS * 365; //Duation in days
    constexpr int TIMESTEP_DAYS = 30;	//Time gap considered
	constexpr double R = 8.314; // J/(mol*K)
    
    //Input distributions of parameters used in simulation sampling (shared by nutrients)
	constexpr double TEMP_MU = 295.15;	//mean temp in K
    constexpr double TEMP_SIGMA = 2.5;	//standard deviation of K
    constexpr double RAD_LAMBDA = 0.15;	//Mean radiation hits per step
    
	std::vector<Nutrient> nutrients = 
	{
        {"vitamin_c", 75000.0, 0.00020, 293.15, 0.0010, {}},
        {"vitamin_a", 84000.0, 0.00010, 293.15, 0.0008, {}}
    };
	
	for (auto& n : nutrients) {
        n.final_level_pct.assign(N_ITERATIONS, 0.0);
    }

    std::random_device rd;
    std::mt19937_64 rng(rd());
    std::normal_distribution<double> temp_dist(TEMP_MU, TEMP_SIGMA);
    std::poisson_distribution<int> rad_dist(RAD_LAMBDA);
    
    // --- 4. Monte Carlo Loop Across All Nutrients ---
    for (int i = 0; i < N_ITERATIONS; ++i) {
        std::vector<double> current_level(nutrients.size(), 100.0);

        for (int day = 0; day < TOTAL_DAYS; day += TIMESTEP_DAYS) 
		{
            const double t_current = temp_dist(rng);
            int rad_hits = rad_dist(rng);
            if (rad_hits < 0) {
                rad_hits = 0;
            }

            for (size_t idx = 0; idx < nutrients.size(); ++idx) 
			{
                if (current_level[idx] <= 0.0) 
				{
                    current_level[idx] = 0.0;
                    continue;
                }

                const auto& n = nutrients[idx];
                const double k_t = n.k_ref_per_day *
                    std::exp(-(n.ea_j_mol / R) * ((1.0 / t_current) - (1.0 / n.t_ref_k)));

                const double thermal_loss =
                    k_t * current_level[idx] * static_cast<double>(TIMESTEP_DAYS);
                const double rad_loss =
                    static_cast<double>(rad_hits) * n.rad_damage_factor * current_level[idx];

                current_level[idx] -= (thermal_loss + rad_loss);
                if (current_level[idx] < 0.0) {
                    current_level[idx] = 0.0;
                }
            }
        }

        for (size_t idx = 0; idx < nutrients.size(); ++idx) {
            nutrients[idx].final_level_pct[i] = current_level[idx];
        }
    }

    // --- 5. Summary & Multi-Column CSV Export ---
    for (const auto& n : nutrients) 
	{
        double sum = 0.0;
        for (double val : n.final_level_pct) {
            sum += val;
        }
        std::cout << n.name << " -> Mean remaining at Year 5: "
                  << (sum / static_cast<double>(N_ITERATIONS)) << "%\n";
    }

    std::ofstream out("multi_nutrient_year5.csv");
    if (!out) {
        std::cerr << "Error: Could not open multi_nutrient_year5.csv\n";
        return 1;
    }

    for (size_t idx = 0; idx < nutrients.size(); ++idx) {
        out << nutrients[idx].name << (idx + 1 < nutrients.size() ? "," : "\n");
    }

    for (int i = 0; i < N_ITERATIONS; ++i) {
        for (size_t idx = 0; idx < nutrients.size(); ++idx) {
            out << nutrients[idx].final_level_pct[i]
                << (idx + 1 < nutrients.size() ? "," : "\n");
        }
    }

    std::cout << "Saved results to multi_nutrient_year5.csv\n";
    return 0;
}