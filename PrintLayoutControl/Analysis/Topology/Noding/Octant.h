#pragma once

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
using namespace System;
using namespace System::Collections;
using namespace System::Text;

using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Noding
			{

				/// <summary>
				/// Octants in the Cartesian plane.
				/// Octants are numbered as follows:
				///  <para>
				///   \2|1/
				///  3 \|/ 0
				///  ---+--
				///  4 /|\ 7
				///   /5|6\ 
				/// </para>
				///  If line segments lie along a coordinate axis, the octant is the lower of the two possible values.
				/// </summary>
				public enum class Octants
				{
					/// <summary>
					/// 
					/// </summary>
					Null = -1,

					/// <summary>
					/// 
					/// </summary>
					Zero = 0,

					/// <summary>
					/// 
					/// </summary>
					One = 1,

					/// <summary>
					/// 
					/// </summary>
					Two = 2,

					/// <summary>
					/// 
					/// </summary>
					Three = 3,

					/// <summary>
					/// 
					/// </summary>
					Four = 4,

					/// <summary>
					/// 
					/// </summary>
					Five = 5,

					/// <summary>
					/// 
					/// </summary>
					Six = 6,

					/// <summary>
					/// 
					/// </summary>
					Seven = 7,

				};

				/// <summary>
				///  Methods for computing and working with <see cref="Octants"/> of the Cartesian plane.
				/// </summary>
				public ref class Octant sealed abstract
				{

					/// <summary>
					/// Returns the octant of a directed line segment (specified as x and y
					/// displacements, which cannot both be 0).
					/// </summary>
					/// <param name="dx"></param>
					/// <param name="dy"></param>
					/// <returns></returns>
				public:
					static Octants GetOctant(double dx, double dy);

					/// <summary>
					/// Returns the octant of a directed line segment from p0 to p1.
					/// </summary>
					/// <param name="p0"></param>
					/// <param name="p1"></param>
					/// <returns></returns>
					static Octants GetOctant(Coordinate ^p0, Coordinate ^p1);

				};
			}
		}
	}
}
