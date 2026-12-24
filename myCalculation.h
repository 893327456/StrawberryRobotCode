#ifndef CALCULATION_H
#define CALCULATION_H
//wlwkdjslkdj
#include<Eigen/Core>
#include<Eigen/Dense>
#include<cmath>


struct POSTRUE
{
	double x;
	double y;
	double z;
	double rx;
	double ry;
	double rz;
};

#define pii 3.14159265358979323846

using namespace Eigen;
class calculation
{
public:
    calculation();
    //最终结果是调用完xyzCamToArm和xyzCamToArm后，将两个函数的输出坐标相加
    void xyzCamToArm(double currentPoseInArm[6], double xyzInCarmera[3], double* xyzResult);

    void setCalibrationPose(double pose[6]);
    void setEye2Arm(double m[3][4]);

    void calToolOffset(double offsetxyz[], double CurrentRzRyRx[], double offsetOut[]);
	void calculateB(POSTRUE Ain, POSTRUE Oin, double angle, bool clockwise, POSTRUE& Bout);
    void rzryrxToRotateMat(double* Rzyx, Matrix3d& rotateMat);
    void RT2Euler(float RT[3][3], double* eulerAngle)
    {
        //用上述方法判断符号可能会出错
        double angleX = atan2f(RT[2][1], RT[2][2]) * 180 / pii;
        double angleY = atan2f(-RT[2][0], sqrtf(RT[0][0] * RT[0][0] + RT[1][0] * RT[1][0])) * 180 / pii;
        double angleZ = atan2f(RT[1][0], RT[0][0]) * 180 / pii;
        eulerAngle[0] = angleZ;
        eulerAngle[1] = angleY;
        eulerAngle[2] = angleX;
    }

//private:
    double calculationPose[6];
    MatrixXd eye2Arm;
};

#endif // CALCULATION_H

