#include "PortableTest.h"

#define _USE_MATH_DEFINES // for C++
#include <cmath>
#include <math.h> 


#include <MapManager.h>

using namespace TheWorld_MapManager;

namespace TheWorldMapManagerUnitTest
{
	TEST_CLASS(TheWorldMapManagerUnitTest)
	{
	public:
		
		TEST_METHOD(TestMethodCreateWD)
		{
			float posX = 2;
			float posZ = 3;
			auto radiusResulting = static_cast<float>(3.60555124);
			auto azimuthResulting = static_cast<float>(0.982793748);
			auto azimuthDegreeResulting = static_cast<float>(56.3099327);

			WorldDefiner WD1(posX, posZ, WDType::elevator, (WDFunctionType::notSet), 0.5, 5000);
			float radius = WD1.getRadius();
			float azimuth = WD1.getAzimuth();
			float azimuthDegree = WD1.getAzimuthDegree();
			Assert::AreEqual(radius, radiusResulting, radius / 1000000);
			Assert::AreEqual(azimuth, azimuthResulting, azimuth / 1000000);
			Assert::AreEqual(azimuthDegree, azimuthDegreeResulting, azimuthDegree / 1000000);

			WorldDefiner WD2(-posX, posZ, WDType::elevator, (WDFunctionType::notSet), 0.5, 5000);
			radius = WD2.getRadius();
			azimuth = WD2.getAzimuth();
			azimuthDegree = WD2.getAzimuthDegree();
			Assert::AreEqual(radius, radiusResulting, radius / 1000000);
			Assert::AreEqual(azimuth, static_cast<float>(M_PI) - azimuthResulting, azimuth / 1000000);
			Assert::AreEqual(azimuthDegree, static_cast<float>(180) - azimuthDegreeResulting, azimuthDegree / 1000000);

			WorldDefiner WD3(-posX, -posZ, WDType::elevator, (WDFunctionType::notSet), 0.5, 5000);
			radius = WD3.getRadius();
			azimuth = WD3.getAzimuth();
			azimuthDegree = WD3.getAzimuthDegree();
			Assert::AreEqual(radius, radiusResulting, radius / 1000000);
			Assert::AreEqual(azimuth, static_cast<float>(M_PI) + azimuthResulting, azimuth / 1000000);
			Assert::AreEqual(azimuthDegree, static_cast<float>(180) + azimuthDegreeResulting, azimuthDegree / 1000000);

			WorldDefiner WD4(posX, -posZ, WDType::elevator, (WDFunctionType::notSet), 0.5, 5000);
			radius = WD4.getRadius();
			azimuth = WD4.getAzimuth();
			azimuthDegree = WD4.getAzimuthDegree();
			Assert::AreEqual(radius, radiusResulting, radius / 1000000);
			Assert::AreEqual(azimuth, static_cast<float>(M_PI) * 2 - azimuthResulting, azimuth / 1000000);
			Assert::AreEqual(azimuthDegree, static_cast<float>(360) - azimuthDegreeResulting, azimuthDegree / 1000000);
		}
		TEST_METHOD(TestMethodAddAndEraseWD1)
	{
			MapManager mapManager;
			mapManager.instrument(true);
			mapManager.consoleDebugMode(true);

			// init
			WorldDefiner WD1(2, 3, WDType::elevator, WDFunctionType::MaxEffectOnWD, static_cast<float>(0.5), static_cast<float>(50));
			mapManager.eraseWD(WD1);
			mapManager.UpdateValues();
			int iNumZero = mapManager.getNumVertexMarkedForUpdate();
			Assert::IsTrue(iNumZero == 0);

			// run
			bool bDeleted = mapManager.eraseWD(WD1);
			Assert::IsTrue(!bDeleted);

			int64_t rowid = mapManager.addWD(WD1);
			Assert::IsTrue(rowid != -1);

			int iNum1 = mapManager.getNumVertexMarkedForUpdate();

			rowid = mapManager.addWD(WD1);
			Assert::IsTrue(rowid == -1);

			int iNum2 = mapManager.getNumVertexMarkedForUpdate();
			Assert::IsTrue(iNum1 == iNum2);

			mapManager.UpdateValues();
			iNumZero = mapManager.getNumVertexMarkedForUpdate();
			Assert::IsTrue(iNumZero == 0);

			bDeleted = mapManager.eraseWD(WD1);
			Assert::IsTrue(bDeleted);

			mapManager.UpdateValues();
			iNumZero = mapManager.getNumVertexMarkedForUpdate();
			Assert::IsTrue(iNumZero == 0);
		}
		TEST_METHOD(TestMethodAddAndEraseWD2)
		{
			MapManager mapManager;
			mapManager.instrument(true);
			mapManager.consoleDebugMode(true);

			// init
			WorldDefiner WD1(2, 3, WDType::elevator, WDFunctionType::MaxEffectOnWD, static_cast<float>(0.5), static_cast<float>(50));
			mapManager.eraseWD(WD1);
			mapManager.UpdateValues();
			int iNumZero = mapManager.getNumVertexMarkedForUpdate();
			Assert::IsTrue(iNumZero == 0);

			// run
			int64_t rowid = mapManager.addWD(WD1);
			Assert::IsTrue(rowid != -1);

			mapManager.UpdateValues();
			iNumZero = mapManager.getNumVertexMarkedForUpdate();
			Assert::IsTrue(iNumZero == 0);

			bool bDeleted = mapManager.eraseWD(WD1);
			Assert::IsTrue(bDeleted);

			mapManager.UpdateValues();
			iNumZero = mapManager.getNumVertexMarkedForUpdate();
			Assert::IsTrue(iNumZero == 0);
		}
		TEST_METHOD(TestMethodAddAndEraseWD3)
		{
			MapManager mapManager;
			mapManager.instrument(true);
			mapManager.consoleDebugMode(true);

			// init
			WorldDefiner WD1(2, 3, WDType::elevator, WDFunctionType::MaxEffectOnWD, static_cast<float>(0.5), static_cast<float>(50));
			mapManager.eraseWD(WD1);
			mapManager.UpdateValues();
			int iNumZero = mapManager.getNumVertexMarkedForUpdate();
			Assert::IsTrue(iNumZero == 0);

			// run
			int64_t rowid = mapManager.addWD(WD1);
			Assert::IsTrue(rowid != -1);
			bool bDeleted = mapManager.eraseWD(WD1);
			Assert::IsTrue(bDeleted);
			mapManager.UpdateValues();
			iNumZero = mapManager.getNumVertexMarkedForUpdate();
			Assert::IsTrue(iNumZero == 0);
		}
	};
}

int main()
{
	PortableTest::TestRunner runner;
	runner.run("TheWorldMapManagerUnitTest", "TestMethodCreateWD", [] { TheWorldMapManagerUnitTest::TheWorldMapManagerUnitTest test; test.TestMethodCreateWD(); });
	runner.run("TheWorldMapManagerUnitTest", "TestMethodAddAndEraseWD1", [] { TheWorldMapManagerUnitTest::TheWorldMapManagerUnitTest test; test.TestMethodAddAndEraseWD1(); });
	runner.run("TheWorldMapManagerUnitTest", "TestMethodAddAndEraseWD2", [] { TheWorldMapManagerUnitTest::TheWorldMapManagerUnitTest test; test.TestMethodAddAndEraseWD2(); });
	runner.run("TheWorldMapManagerUnitTest", "TestMethodAddAndEraseWD3", [] { TheWorldMapManagerUnitTest::TheWorldMapManagerUnitTest test; test.TestMethodAddAndEraseWD3(); });
	return runner.finish();
}
