#ifndef FUNC_H
#define FUNC_H

float step(float val, float threshold);
float linear(float val, float threshold);
float tansig(float val, float threshold);
float logsig(float val, float threshold);
float tansig_der(float val, float threshold);
float logsig_der(float val, float threshold);

#endif