#include <iostream>
#include <vector>
#include <random>
#include "utils.h"
#include "func.h"
using std::cout, std::endl, std::string, std::vector, std::random_device, std::mt19937, std::uniform_real_distribution;


#define l_rate 0.5




//Neural Net Model
class NeuralNet{
    vector<vector<float>> LAYERS;
    vector<float (*)(float, float)> FUNCTIONS;
    vector<float (*)(float, float)> FNC_DER;
    vector<float> THRESHOLDS;
    vector<vector<vector<float>>> WEIGHTS;
    vector<vector<float>> BIASES;
    float LEARNING_RATE;

  public:
    NeuralNet(vector<int> &nodes, vector<float> &thresholds, vector<float (*)(float, float)> &functions, vector<float (*)(float, float)> &fnc_der){
        //initialize rng(mersenne-twister)
        random_device rd;
        mt19937 generator(rd());
        uniform_real_distribution<float> distrib(0.0f, nextafter(1.0f, 2.0f));

        //initializing structure
        for(int i = 0;  i < nodes.size(); i++){
            LAYERS.emplace_back(nodes[i]);
        }

        //initializing transfer functions and their derivatives
        this->FUNCTIONS = functions;
        this->FNC_DER = fnc_der;

        //initializing transfer function thresholds
        this->THRESHOLDS = thresholds;

        //initializing weights
        for(int i = 0;  i < nodes.size()-1; i++){
            vector<vector<float>> weight_matrix(nodes[i], vector<float>(nodes[i+1]));
            for (auto j = 0; j < nodes[i]; j++) {
                for (auto k = 0; k < nodes[i+1]; k++) {
                    weight_matrix[j][k] = distrib(generator);
                }
            }
            WEIGHTS.push_back(weight_matrix);
        }

        //initializing biases
        for(int i = 0; i < nodes.size()-1; i++){
            vector<float> bias;
            for(int j = 0; j < nodes[i+1]; j++){
                bias.push_back(distrib(generator));
            }
            BIASES.push_back(bias);
        }

        //initializing learing rate
        LEARNING_RATE = l_rate;
    }

    void feedFwd(){
        for(int i = 0; i < LAYERS.size()-1; i++){
            for(int j = 0; j < LAYERS[i+1].size(); j++){
                LAYERS[i+1][j] = BIASES[i][j];
                for(int k = 0; k < LAYERS[i].size(); k++){
                    LAYERS[i+1][j] += LAYERS[i][k]*WEIGHTS[i][k][j];
                }
                LAYERS[i+1][j] = FUNCTIONS[i](LAYERS[i+1][j], THRESHOLDS[i]);
            }
        }
    }

    void backProp(vector<float> &target){
        vector<float> derr;
        //derivative of error wrt input to output layer
        for(int i = 0; i < LAYERS.back().size(); i++){
            float out_err = target[i] - LAYERS.back()[i];
            if(out_err != 0){
                derr.push_back(-(target[i] - LAYERS.back()[i])*(FNC_DER.back()(LAYERS.back()[i], THRESHOLDS.back())));
            }
        }

        if(derr.size() == 0) return;

        //initializing del to store the output level del
        vector<vector<float>> del = vector<vector<float>>(LAYERS.size()-1);
        del.back() = derr;

        //hidden layers
        for(int i = del.size()-2; i >= 0; i--){
            for(int j = 0; j < LAYERS[i+1].size(); j++){
                float wt_sum = 0.0f;
                for(int k = 0; k < del[i+1].size(); k++){
                    wt_sum += del[i+1][k]*WEIGHTS[i+1][j][k];
                }
                del[i].push_back(wt_sum*FNC_DER[i](LAYERS[i+1][j], THRESHOLDS[i]));
            }
        }

        //update weights
        for(int i = 0; i < WEIGHTS.size(); i++){
            for(int j = 0; j < WEIGHTS[i].size(); j++){
                for(int k = 0; k < WEIGHTS[i][j].size(); k++){
                    WEIGHTS[i][j][k] -= LEARNING_RATE*del[i][k]*LAYERS[i][j];
                }
            }
        }

        //update biases
        for(int i = 0; i < BIASES.size(); i++){
            for(int j = 0; j < BIASES[i].size(); j++){
                BIASES[i][j] -= LEARNING_RATE*del[i][j];
            }
        }
    }

    void runNN(vector<float> &inputs, vector<float> &outputs, int iters=1){
        LAYERS[0] = inputs;
        int disp_tr = iters/100;
        cout << "\n\n" << "training:\t";
        while(iters != 0){
            feedFwd();
            backProp(outputs);
            --iters;
            if(iters%disp_tr == 0) cout << "/";
        }
        cout << "\n\n" << endl;
        feedFwd();
    }

    //class-util
    void displayNN(){
        display(LAYERS, "Layers");
        display(WEIGHTS, "Weights");
        cout << "LEARNING RATE: " << LEARNING_RATE << "\n\n\n" << endl;
    }
};



int main(){
    vector<int> perceptrons = {2, 3, 2};
    vector<float> fnc_thresh = {0.5f, 1.0f};
    vector<float (*)(float, float)> fnc = {logsig, tansig}, fnc_der = {logsig_der, tansig_der};
    NeuralNet ANN(perceptrons, fnc_thresh, fnc, fnc_der);

    ANN.displayNN();

    vector<float> input = {-1.0f, 1.0f};
    vector<float> output = {0.4f, 0.07f};

    ANN.runNN(input, output, 15000000);

    ANN.displayNN();

    
    
    return 0;
}