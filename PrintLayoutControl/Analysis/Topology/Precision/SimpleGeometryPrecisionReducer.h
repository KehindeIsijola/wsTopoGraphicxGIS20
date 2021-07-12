#pragma once

using namespace System;

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/  Alternately, you can access an earlier version of this content from
// the Net Topology Suite, which is protected by the GNU Lesser Public License
// http://www.gnu.org/licenses/lgpl.html and the sourcecode for the Net Topology Suite
// can be obtained here: http://sourceforge.net/projects/nts.
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from the Net Topology Suite
//
// The Initial Developer to integrate this code into MapWindow 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Collections::Generic;
using namespace MapWindow::Geometries::Utilities;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Precision
			{
				/// <summary>
				/// Reduces the precision of a <c>Geometry</c>
				/// according to the supplied {PrecisionModel}, without
				/// attempting to preserve valid topology.
				/// The topology of the resulting point may be invalid if
				/// topological collapse occurs due to coordinates being shifted.
				/// It is up to the client to check this and handle it if necessary.
				/// Collapses may not matter for some uses. An example
				/// is simplifying the input to the buffer algorithm.
				/// The buffer algorithm does not depend on the validity of the input point.
				/// </summary>
				public ref class SimpleGeometryPrecisionReducer
				{
				private:
					initonly PrecisionModel ^_newPrecisionModel;
					bool _removeCollapsed = true;
					bool _changePrecisionModel = false;

					/// <summary>
					/// 
					/// </summary>
					/// <param name="pm"></param>
				public:
					SimpleGeometryPrecisionReducer(PrecisionModel ^pm);

					/// <summary>
					/// Sets whether the reduction will result in collapsed components
					/// being removed completely, or simply being collapsed to an (invalid)
					/// Geometry of the same type.
					/// </summary>
					property bool RemoveCollapsedComponents
					{
						virtual bool get();
						virtual void set(bool value);
					}

					/// <summary>
					/// Gets/Sets whether the PrecisionModel of the new reduced Geometry
					/// will be changed to be the PrecisionModel supplied to
					/// specify the reduction.  
					/// The default is to not change the precision model.
					/// </summary>
					property bool ChangePrecisionModel
					{
						virtual bool get();
						virtual void set(bool value);
					}

					/// <summary>
					/// 
					/// </summary>
					/// <param name="geom"></param>
					/// <returns></returns>
					virtual IGeometry ^Reduce(IGeometry ^geom);

					/// <summary>
					/// 
					/// </summary>
				private:
					ref class PrecisionReducerCoordinateOperation : GeometryEditor::CoordinateOperation
					{
					private:
						initonly SimpleGeometryPrecisionReducer ^_container;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="container"></param>
					public:
						PrecisionReducerCoordinateOperation(SimpleGeometryPrecisionReducer ^container);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="coordinates"></param>
						/// <param name="geom"></param>
						/// <returns></returns>
						virtual IList<Coordinate^> ^Edit(IList<Coordinate^> ^coordinates, IGeometry ^geom) override;
					};
				};
			}
		}
	}
}
