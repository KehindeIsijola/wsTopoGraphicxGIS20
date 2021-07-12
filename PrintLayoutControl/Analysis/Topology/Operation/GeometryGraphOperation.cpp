#include "GeometryGraphOperation.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{

				LineIntersector ^GeometryGraphOperation::lineIntersector::get()
				{
					return li;
				}

				void GeometryGraphOperation::lineIntersector::set(LineIntersector ^value)
				{
					li = value;
				}

				GeometryGraphOperation::GeometryGraphOperation(IGeometry ^g0, IGeometry ^g1)
				{
					// use the most precise model for the result
					if (g0->PrecisionModel->CompareTo(g1->PrecisionModel) >= 0)
					{
						 ComputationPrecision = gcnew PrecisionModel(g0->PrecisionModel);
					}
					else
					{
						ComputationPrecision = gcnew PrecisionModel(g1->PrecisionModel);
					}

					arg = gcnew array<GeometryGraph^>(2);
					arg[0] = gcnew GeometryGraph(0, g0);
					arg[1] = gcnew GeometryGraph(1, g1);
				}

				GeometryGraphOperation::GeometryGraphOperation(IGeometry ^g0)
				{
					ComputationPrecision = gcnew PrecisionModel(g0->PrecisionModel);

					arg = gcnew array<GeometryGraph^>(1);
					arg[0] = gcnew GeometryGraph(0, g0);
				}

				IGeometry ^GeometryGraphOperation::GetArgGeometry(int i)
				{
					return arg[i]->Geometry;
				}

				PrecisionModel ^GeometryGraphOperation::ComputationPrecision::get()
				{
					return resultPrecisionModel;
				}

				void GeometryGraphOperation::ComputationPrecision::set(PrecisionModel ^value)
				{
					resultPrecisionModel = value;
					lineIntersector->PrecisionModel = resultPrecisionModel;
				}
			}
		}
	}
}
