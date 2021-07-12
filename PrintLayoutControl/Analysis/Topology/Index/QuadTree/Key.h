#pragma once
#include "DoubleBits.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Geometries/Envelope.h"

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
using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Index
			{
				namespace Quadtree
				{
					/// <summary> 
					/// A Key is a unique identifier for a node in a quadtree.
					/// It contains a lower-left point and a level number. The level number
					/// is the power of two for the size of the node envelope.
					/// </summary>
					public ref class Key
					{
						/// <summary>
						/// 
						/// </summary>
						/// <param name="env"></param>
						/// <returns></returns>
					public:
						static int ComputeQuadLevel(Envelope ^env);

						// the fields which make up the key
					private:
						Coordinate ^pt = gcnew Coordinate();
						int level = 0;

						// auxiliary data which is derived from the key for use in computation
						Envelope ^env = nullptr;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="itemEnv"></param>
					public:
						Key(Envelope ^itemEnv);

						/// <summary>
						/// 
						/// </summary>
						property Coordinate ^Point
						{
							virtual Coordinate ^get();
						}

						/// <summary>
						/// 
						/// </summary>
						property int Level
						{
							virtual int get();
						}

						/// <summary>
						/// 
						/// </summary>
						property Envelope ^Envelope
						{
							virtual Geometries::Envelope ^get();
						}

						/// <summary>
						/// 
						/// </summary>
						property Coordinate ^Centre
						{
							virtual Coordinate ^get();
						}

						/// <summary>
						/// Return a square envelope containing the argument envelope,
						/// whose extent is a power of two and which is based at a power of 2.
						/// </summary>
						/// <param name="itemEnv"></param>
						virtual void ComputeKey(Geometries::Envelope ^itemEnv);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="level"></param>
						/// <param name="itemEnv"></param>
					private:
						void ComputeKey(int level, Geometries::Envelope ^itemEnv);
					};
				}
			}
		}
	}
}
