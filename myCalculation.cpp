#include "myCalculation.h"
#define M_PI 3.141592654
calculation::calculation()
{
    eye2Arm.resize(3,4);
    double m_calculationPose[] = {-28.665, -267.3535, 221.5065, -50.2497, 0, -180};
    double m_eyeArm[3][4] = {{-0.99432, -0.10508, -0.01715, 14.20274},
                         {-0.10465, 0.99422, -0.0241, -348.1744},
                         {0.01958, -0.02217, -0.99956, 380.5345}};

	//double m_eyeArm[3][4] = { {0.96717413, 0.09897465, -0.23404747, 24.5259273 },
	//				 {-0.12346674, 0.98803872, -0.09238747, 8.37438063},
	//				 {0.22210395, 0.11825185, 0.96782557, -13.00314066} };
    setCalibrationPose(m_calculationPose);
    setEye2Arm(m_eyeArm);
}

void calculation::setCalibrationPose(double pose[6])
{
    for(int i = 0;i < 6;i++)
    {
        calculationPose[i] = pose[i];
    }
}

void calculation::xyzCamToArm(double currentPoseInArm[6], double xyzInCarmera[3], double* xyzResult)
{
    double Currentrzryrx[3] = {currentPoseInArm[3], currentPoseInArm[4],currentPoseInArm[5]};
    Matrix3d CurrenABC_Arm_Mat;
    double Calibratrzryrx[] = {calculationPose[3], calculationPose[4],calculationPose[5]};
    Matrix3d CalibrartABC_Arm;
    rzryrxToRotateMat(Currentrzryrx, CurrenABC_Arm_Mat);
    rzryrxToRotateMat(Calibratrzryrx, CalibrartABC_Arm);
    MatrixXd move = CurrenABC_Arm_Mat * CalibrartABC_Arm.inverse();
    Eigen::MatrixXd CurrentXYZ_Cam(4,1);
    CurrentXYZ_Cam << xyzInCarmera[0], xyzInCarmera[1],xyzInCarmera[2], 1;
    MatrixXd result = eye2Arm * CurrentXYZ_Cam;
    MatrixXd resultSec(3,1);
    resultSec << result(0),result(1),result(2);
    MatrixXd resultCam = move * resultSec;
    MatrixXd CalibrationPose(3,1);
    CalibrationPose << calculationPose[0], calculationPose[1], calculationPose[2];
    MatrixXd CalibrationMove = move * CalibrationPose;
    MatrixXd CurrenABC_Arm(3,1);
    CurrenABC_Arm << currentPoseInArm[0], currentPoseInArm[1],currentPoseInArm[2];
    MatrixXd Result = CurrenABC_Arm + resultCam - CalibrationMove;
    xyzResult[0] = Result(0);
    xyzResult[1] = Result(1);
    xyzResult[2] = Result(2);
    int asd = 0;
}

void calculation::rzryrxToRotateMat(double* Rzyx, Matrix3d &rotateMat)
{
    Matrix3d rz(3,3);
    rz << cos(Rzyx[0]/180*M_PI), sin(Rzyx[0]/180*M_PI),0,
            -sin(Rzyx[0]/180*M_PI),cos(Rzyx[0]/180*M_PI),0,
            0,0,1;

    Matrix3d ry(3,3);
    ry << cos(Rzyx[1]/180*M_PI), 0, -sin(Rzyx[1]/180*M_PI),
            0,1,0,
          sin(Rzyx[1]/180*M_PI),0,cos(Rzyx[1]/180*M_PI);

    Matrix3d rx(3,3);
    rx << 1,0,0,
          0,cos(Rzyx[2]/180*M_PI), sin(Rzyx[2]/180*M_PI),
          0,-sin(Rzyx[2]/180*M_PI),cos(Rzyx[2]/180*M_PI);

    rotateMat = rz.inverse() * ry.inverse() * rx.inverse();

}


void calculation::setEye2Arm(double m[3][4])
{
    eye2Arm << m[0][0],m[0][1],m[0][2],m[0][3],
               m[1][0],m[1][1],m[1][2],m[1][3],
               m[2][0],m[2][1],m[2][2],m[2][3];

}


void calculation::calToolOffset(double offsetxyz[], double CurrentRzRyRx[], double offsetOut[])
{
    Matrix3d CurrentRzRyRx_Mat;
    rzryrxToRotateMat(CurrentRzRyRx, CurrentRzRyRx_Mat);
    Eigen::MatrixXd offsetxyz_Mat(1,3);
    Eigen::Matrix3d test;
    offsetxyz_Mat << offsetxyz[0], offsetxyz[1],offsetxyz[2];
    Eigen::MatrixXd result = offsetxyz_Mat * CurrentRzRyRx_Mat.inverse();
    offsetOut[0] = result(0);
    offsetOut[1] = result(1);
    offsetOut[2] = result(2);
}



void calculation::calculateB(POSTRUE Ain, POSTRUE Oin, double angle, bool clockwise, POSTRUE& Bout)
{
	// 处理顺时针旋转：角度取负

	double theta = clockwise ? -angle : angle;
	theta = theta * M_PI / 180;//转弧度 
	// 计算点B位置
	Vector3d A(Ain.x, Ain.y, Ain.z);
	Vector3d O(Oin.x, Oin.y, Oin.z);
	Vector3d OA = A - O;
	Matrix3d R_z;
	R_z << cos(theta), -sin(theta), 0,
		sin(theta), cos(theta), 0,
		0, 0, 1;
	Vector3d OB = R_z * OA;
	Vector3d B = O + OB;
	Bout.x = B(0);
	Bout.y = B(1);
	Bout.z = B(2);  // 由于绕Z旋转，zb = za

	// 计算点A的姿态旋转矩阵（ZYX顺序）
	Matrix3d R_A = AngleAxisd(Ain.rz * M_PI / 180, Vector3d::UnitZ()) *
		AngleAxisd(Ain.ry * M_PI / 180, Vector3d::UnitY()) *
		AngleAxisd(Ain.rx * M_PI / 180, Vector3d::UnitX()).toRotationMatrix();

	// 计算点B的姿态旋转矩阵
	Matrix3d R_B = R_z * R_A;

	// 将R_B转换为欧拉角（ZYX顺序，返回顺序为[Rzb, Ryb, Rxb]）
	Vector3d euler_B = R_B.eulerAngles(2, 1, 0);
	Bout.rz = euler_B(0) * 180 / M_PI;
	Bout.ry = euler_B(1) * 180 / M_PI;
	Bout.rx = euler_B(2) * 180 / M_PI;
}


