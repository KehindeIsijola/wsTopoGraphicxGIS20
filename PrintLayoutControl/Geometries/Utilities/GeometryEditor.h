#pragma once

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryFactory; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometry; } }
namespace TopoGraphicxGIS { namespace Geometries { namespace Utilities { ref class GeometryEditorOperation; } } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IPolygon; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryCollection; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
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
// The Initial Developer to integrate this code into TopoGraphicxGIS 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Analysis::Topology::Utilities;


namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		namespace Utilities
		{
			/// <summary> 
			/// Supports creating a new <c>Geometry</c> which is a modification of an existing one.
			/// Geometry objects are intended to be treated as immutable.
			/// This class allows you to "modify" a Geometry
			/// by traversing it and creating a new Geometry with the same overall structure but
			/// possibly modified components.
			/// The following kinds of modifications can be made:
			/// <para>
			/// The values of the coordinates may be changed.
			/// Changing coordinate values may make the result Geometry invalid;
			/// this is not checked by the GeometryEditor.
			/// </para>
			/// <para>The coordinate lists may be changed
			/// (e.g. by adding or deleting coordinates).
			/// The modifed coordinate lists must be consistent with their original parent component
			/// (e.g. a LinearRing must always have at least 4 coordinates, and the first and last
			/// coordinate must be equal).
			/// </para>
			/// <para>Components of the original point may be deleted
			/// (e.g. holes may be removed from a Polygon, or LineStrings removed from a MultiLineString).
			/// Deletions will be propagated up the component tree appropriately.
			/// </para>
			/// Notice that all changes must be consistent with the original Geometry's structure
			/// (e.g. a Polygon cannot be collapsed into a LineString).
			/// The resulting Geometry is not checked for validity.
			/// If validity needs to be enforced, the new Geometry's IsValid should be checked.
			/// </summary>    
			public ref class GeometryEditor
			{
				/// <summary> 
				/// The factory used to create the modified Geometry.
				/// </summary>
			private:
				IGeometryFactory ^factory;

				/// <summary> 
				/// Creates a new GeometryEditor object which will create
				/// an edited <c>Geometry</c> with the same {GeometryFactory} as the input Geometry.
				/// </summary>
			public:
				GeometryEditor();

				/// <summary> 
				/// Creates a new GeometryEditor object which will create
				/// the edited Geometry with the given GeometryFactory.
				/// </summary>
				/// <param name="factory">The GeometryFactory to create the edited Geometry with.</param>
				GeometryEditor(IGeometryFactory ^factory);

				/// <summary> 
				/// Edit the input <c>Geometry</c> with the given edit operation.
				/// Clients will create subclasses of GeometryEditorOperation or
				/// CoordinateOperation to perform required modifications.
				/// </summary>
				/// <param name="geometry">The Geometry to edit.</param>
				/// <param name="operation">The edit operation to carry out.</param>
				/// <returns>A new <c>Geometry</c> which is the result of the editing.</returns>
				virtual IGeometry ^Edit(IGeometry ^geometry, GeometryEditorOperation ^operation);

				/// <summary>
				/// 
				/// </summary>
				/// <param name="polygon"></param>
				/// <param name="operation"></param>
				/// <returns></returns>
			private:
				IPolygon ^EditPolygon(IGeometry ^polygon, GeometryEditorOperation ^operation);

				/// <summary>
				/// 
				/// </summary>
				/// <param name="collection"></param>
				/// <param name="operation"></param>
				/// <returns></returns>
				IGeometryCollection ^EditGeometryCollection(IGeometry ^collection, GeometryEditorOperation ^operation);

				/// <summary> 
				/// A interface which specifies an edit operation for Geometries.
				/// </summary>
			public:
				interface class GeometryEditorOperation
				{
					/// <summary>
					/// Edits a Geometry by returning a new Geometry with a modification.
					/// The returned Geometry might be the same as the Geometry passed in.
					/// </summary>
					/// <param name="geometry">The Geometry to modify.</param>
					/// <param name="factory">
					/// The factory with which to construct the modified Geometry
					/// (may be different to the factory of the input point).
					/// </param>
					/// <returns>A new Geometry which is a modification of the input Geometry.</returns>
					IGeometry ^Edit(IGeometry ^geometry, IGeometryFactory ^factory);
				};

				/// <summary>
				/// A GeometryEditorOperation which modifies the coordinate list of a <c>Geometry</c>.
				/// Operates on Geometry subclasses which contains a single coordinate list.
				/// </summary>      
			public:
				ref class CoordinateOperation abstract : GeometryEditorOperation
				{
					/// <summary>
					/// 
					/// </summary>
					/// <param name="geometry"></param>
					/// <param name="factory"></param>
					/// <returns></returns>
				public:
					virtual IGeometry ^Edit(IGeometry ^geometry, IGeometryFactory ^factory);

					/// <summary> 
					/// Edits the array of <c>Coordinate</c>s from a <c>Geometry</c>.
					/// </summary>
					/// <param name="coordinates">The coordinate array to operate on.</param>
					/// <param name="geometry">The point containing the coordinate list.</param>
					/// <returns>An edited coordinate array (which may be the same as the input).</returns>
					virtual IList<Coordinate^> ^Edit(IList<Coordinate^> ^coordinates, IGeometry ^geometry) abstract;
				};
			};
		}
	}
}
