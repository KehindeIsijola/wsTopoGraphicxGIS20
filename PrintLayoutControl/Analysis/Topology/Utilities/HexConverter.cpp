#include "HexConverter.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Utilities
			{

				HexConverter::HexConverter()
				{
				}

				String ^HexConverter::ConvertAny2Any(String ^valueIn, int baseIn, int baseOut)
				{
					  String ^result = "Error";

					  valueIn = valueIn->ToUpper();
					  String ^ const codice = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";

					  // test per limite errato sulle basi in input e/o in output
					 if ((baseIn < 2) || (baseIn > 36) || (baseOut < 2) || (baseOut > 36))
					 {
									return result;
					 }

					 if (valueIn->Trim()->Length == 0)
					 {
								   return result;
					 }

					 // se baseIn e baseOut sono uguali la conversione � gi� fatta!
					 if (baseIn == baseOut)
					 {
								  return valueIn;
					 }

					 // determinazione del valore totale
					 double valore = 0;
					 try
					 {
						  // se il campo � in base 10 non c'� bisogno di calcolare il valore
						  if (baseIn == 10)
						  {
							  valore = double::Parse(valueIn);
						  }
						  else
						  {
								array<Char> ^c = valueIn->ToCharArray();

								// mi serve per l'elevazione a potenza e la trasformazione
								// in valore base 10 della cifra
								int posizione = c->Length;

								// ciclo sui caratteri di valueIn
								// calcolo del valore decimale

								for (int k = 0; k < c->Length; k++)
								{
									  // valore posizionale del carattere
									  int valPos = codice->IndexOf(c[k]);

									  // verifica per caratteri errati
									  if ((valPos < 0) || (valPos > baseIn - 1))
									  {
												 return result;
									  }

									  posizione--;
									  valore += valPos * Math::Pow(safe_cast<double>(baseIn), safe_cast<double>(posizione));
								}
						  }

						  // generazione del risultato final
						  // se il risultato da generare � in base 10 non c'�
						  // bisogno di calcoli
						  if (baseOut == 10)
						  {
								   result = valore.ToString();
						  }

						  else
						  {
								   result = String::Empty;
								   while (valore > 0)
								   {
										int resto = safe_cast<int>(valore % baseOut);
										valore = (valore - resto) / baseOut;
										result = codice->Substring(resto,1) + result;
								   }
						  }

					 }
					 catch (Exception ^ex)
					 {
							  result = ex->Message;
					 }
					 return result;
				}
			}
		}
	}
}
