/**********************************************************************
 *  Mönsterigenkänning readme.txt
 **********************************************************************/

/**********************************************************************
 *  Empirisk    Fyll i tabellen nedan med riktiga körtider i sekunder
 *  analys      när det känns vettigt att vänta på hela beräkningen.
 *              Ge uppskattningar av körtiden i övriga fall.
 *
 **********************************************************************/
   
      N       brute                       sortering
 ------------------------------------------------------------------
    150     27   ms        			        40 ms
    200     70   ms				            75 ms
    300     226  ms			                119 ms
    400     529   ms                        201 ms    
    800     4079  ms                        691 ms
   1600     32209  ms                       2876 ms
   3200     257931  ms (visades inte)       11725 ms
   6400     (för långt att mäta)            51138 ms
  12800     (för långt att mäta)            205887 ms


/**********************************************************************
 *  Teoretisk   Ge ordo-uttryck för värstafallstiden för programmen som
 *  analys      en funktion av N. Ge en kort motivering.
 *
 **********************************************************************/

Brute: För brute så finns fyra for loppar som går genom listan, alltså algoitmen itererar fyra gånger över listan, vilket ger ordo-uttrycket O(n^4). Alltså värstafallstiden är O(n^4)

Sortering: För sortering algoritmen så itererar den över listan två gånger, därefter itterar den över alla lutningar i förhållande till en viss punkt, vilket ger i värstafall ordo-uttrycket O(n^2 * log(n))
