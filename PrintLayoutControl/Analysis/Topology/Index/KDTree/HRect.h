#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace KDTree { ref class HPoint; } } } }

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/  Alternately, you can access an earlier version of this content from
// the the original author of the file, which is an adaptation of the Java KDTree library implemented by Levy 
// and Heckel. This simplified version is written by Marco A. Alvarez
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from the KDTreeDll
//
// The Initial Developer to integrate this code into MapWindow 6.0 is Ted Dunsford, shortly after 
// Allen Anselmo first added it to MapWinGeoProc in August 2008.  
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace KDTree
			{
				/// <summary>
				/// Hyper-Rectangle class supporting KDTree class
				/// </summary>
				public ref class HRect : ICloneable
				{
					// Internal is being used for performance for KD calculations, where these would normally be private.
					#pragma region Internal Variables

					/// <summary>
					/// Minimum values
					/// </summary>
				internal:
					HPoint ^_min;

					/// <summary>
					/// Maximum values
					/// </summary>
					HPoint ^_max;

					#pragma endregion

					/// <summary>
					/// Constructs a new instance of a rectangle binding structure based on a specified number of dimensions
					/// </summary>
					/// <param name="numDimensions">An integer representing the number of dimensions.  For X, Y coordinates, this should be 2.</param>
				public:
					HRect(int numDimensions);

					/// <summary>
					/// Creates a new bounding rectangle based on the two coordinates specified.  It is assumed that
					/// the vmin and vmax coordinates have already been correctly calculated.
					/// </summary>
					/// <param name="vmin"></param>
					/// <param name="vmax"></param>
					HRect(HPoint ^vmin, HPoint ^vmax);

					/// <summary>
					/// Creates a duplicate of this object
					/// </summary>
					/// <returns>An object duplicate of this object</returns>
					virtual Object ^Clone() sealed;

					/// <summary>
					/// Creates a duplicate of this bounding box using the existing minimum and maximum.
					/// </summary>
					/// <returns>An HRect duplicate of this object</returns>
					HRect ^Copy();


					/// <summary>
					/// Calculates the closest point on the hyper-extent to the specified point.
					/// from Moore's eqn. 6.6
					/// </summary>
					/// <param name="t"></param>
					/// <returns></returns>
					HPoint ^Closest(HPoint ^t);

					/// <summary>
					/// This method calculates the furthest point on the rectangle
					/// from the specified point.  This is to determine if it is
					/// possible for any of the members of the closer rectangle
					/// to be positioned further away from the test point than
					/// the points in the hyper-extent that is further from the point.
					/// </summary>
					/// <param name="t"></param>
					/// <returns></returns>
					HPoint ^Farthest(HPoint ^t);


					/// <summary>
					/// Calculates a new HRect object that has a nearly infinite bounds.
					/// </summary>
					/// <param name="d">THe number of dimensions to use</param>
					/// <returns>A new HRect where the minimum is negative infinity, and the maximum is positive infinity</returns>
					/// <remarks>Used in initial conditions of KDTree.nearest()</remarks>
					static HRect ^InfiniteHRect(int d);

					/// <summary>
					/// If the specified HRect does not intersect this HRect, this returns null.  Otherwise,
					/// this will return a smaller rectangular region that represents the intersection
					/// of the two bounding regions.
					/// </summary>
					/// <param name="region">Another HRect object to intersect with this one.</param>
					/// <returns>The HRect that represents the intersection area for the two bounding boxes.</returns>
					/// <remarks>currently unused</remarks>
					HRect ^Intersection(HRect ^region);

					/// <summary>
					/// Gets the current hyper-volume.  For 1D, this is Length.  For 2D this is Area.  For 3D this is Volume.
					/// </summary>
					property double HyperVolume
					{
						double get();
					}

					/// <summary>
					/// Creates a string that represents this bounding box
					/// </summary>
					/// <returns>A String</returns>
					virtual String ^ToString() override;

					/// <summary>
					/// Gets or sets the minimum coordinate (containing the smaller value) in all dimensions.
					/// </summary>
					property HPoint ^Minimum
					{
						HPoint ^get();
						void set(HPoint ^value);
					}

					/// <summary>
					/// Gets or sets the maximum coordinate
					/// </summary>
					property HPoint ^Maximum
					{
						HPoint ^get();
						void set(HPoint ^value);
					}

					/// <summary>
					/// Gets the number of ordinates for this rectangular structure (based on the minimum HPoint)
					/// </summary>
					property int NumOrdinates
					{
						int get();
					}
				};
			}
		}
	}
}
