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

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Index
			{
				namespace Bintree
				{
					/// <summary> 
					/// Represents an (1-dimensional) closed interval on the Real number line.
					/// </summary>
					public ref class Interval
					{
					private:
						double min = 0, max = 0;

						/// <summary>
						/// 
						/// </summary>
					public:
						property double Min
						{
							virtual double get();
							virtual void set(double value);
						}

						/// <summary>
						/// 
						/// </summary>
						property double Max
						{
							virtual double get();
							virtual void set(double value);
						}

						/// <summary>
						/// 
						/// </summary>
						property double Width
						{
							virtual double get();
						}

						/// <summary>
						/// 
						/// </summary>
						Interval();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="min"></param>
						/// <param name="max"></param>
						Interval(double min, double max);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="interval"></param>
						Interval(Interval ^interval);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="min"></param>
						/// <param name="max"></param>
						virtual void Init(double min, double max);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="interval"></param>
						virtual void ExpandToInclude(Interval ^interval);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="interval"></param>
						/// <returns></returns>
						virtual bool Overlaps(Interval ^interval);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="min"></param>
						/// <param name="max"></param>
						/// <returns></returns>
						virtual bool Overlaps(double min, double max);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="interval"></param>
						/// <returns></returns>
						virtual bool Contains(Interval ^interval);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="min"></param>
						/// <param name="max"></param>
						/// <returns></returns>
						virtual bool Contains(double min, double max);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="p"></param>
						/// <returns></returns>
						virtual bool Contains(double p);
					};
				}
			}
		}
	}
}
