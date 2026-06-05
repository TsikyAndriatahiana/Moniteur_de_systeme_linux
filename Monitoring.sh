#!/bin/bash

Get_Pourcent_RAM()
{
    TOP_OUT=$(top -bn1 | tail -n +8)
    RAM=$(echo "$TOP_OUT" | awk '{var += $10} END {print var}' | tr ',' '.')
    echo " Pourcent_RAM : $RAM % "
    if awk -v a="$RAM" -v b="75" 'BEGIN {exit !(a > b)}'
    then
        notify-send "Alerte RAM" " Le RAM dépasse 75 %"
        nbr_line=$(echo "$TOP_OUT" | wc -l)
        max=$(echo "$TOP_OUT" | awk 'NR==1 {print $10}' | tr ',' '.')
            for (( i=1 ; i <= $nbr_line ; i++ ))
            do
                valeur=$(echo "$TOP_OUT" | awk -v ligne="$i" 'NR==ligne {print $10}' | tr ',' '.')
                if awk -v v="$valeur" -v m="$max" 'BEGIN {exit !(v >= m)}'; then
                max=$valeur
                position=$i
                fi
            done
        nom_com=$(echo "$TOP_OUT" | awk -v p="$position" 'NR == p {print $12}')
        pid=$(echo "$TOP_OUT" | awk -v p="$position" 'NR == p {print $1}')
        echo -e "->le RAM le plus élevé: \n -->$pid  $nom_com  $max"
    fi
}

Get_Pourcent_CPU()
{
    TOP_OUT=$(top -bn1 | tail -n +8)
    CPU=$(echo "$TOP_OUT" | awk '{var += $9} END {print var}' | tr ',' '.')
    echo " Pourcent_CPU : $CPU % "
    if awk -v a="$CPU" -v b="80" 'BEGIN {exit !(a > b)}'
    then
        notify-send "Alerte CPU" " Le CPU dépasse 80 %"
        nbr_line=$(echo "$TOP_OUT" | wc -l)
        max=$(echo "$TOP_OUT" | awk 'NR==1 {print $9}' | tr ',' '.')
            for (( i=1 ; i <= $nbr_line ; i++ ))
            do
                valeur=$(echo "$TOP_OUT" | awk -v ligne="$i" 'NR==ligne {print $9}' | tr ',' '.')
                if awk -v v="$valeur" -v m="$max" 'BEGIN {exit !(v >= m)}'; then
                max=$valeur
                position=$i
                fi
            done
        nom_com=$(echo "$TOP_OUT" | awk -v p="$position" 'NR == p {print $12}')
        pid=$(echo "$TOP_OUT" | awk -v p="$position" 'NR == p {print $1}')
        echo -e "->le CPU le plus élevé: \n -->$pid  $nom_com  $max"
    fi
}

Get_Pourcent_Disque()
{
    DISK_OUT=$(df -h | tail -n +2)
    DISK=$(echo "$DISK_OUT" | awk '{gsub(/%/,"",$5); var += $5} END {print var}' | tr ',' '.')
    echo " Pourcent_DISQUE : $DISK % "
    if awk -v a="$DISK" -v b="80" 'BEGIN {exit !(a > b)}'
    then
        notify-send "Alerte DISK" " Le DISK dépasse 80 %"
        nbr_line=$(echo "$DISK_OUT" | wc -l)
        max=$(echo "$DISK_OUT" | awk 'NR==1 {gsub(/%/,"",$5); print $5}')
        for (( i=1 ; i <= $nbr_line ; i++ ))
        do
            valeur=$(echo "$DISK_OUT" | awk -v ligne="$i" 'NR==ligne {gsub(/%/,"",$5); print $5}')
            if awk -v v="$valeur" -v m="$max" 'BEGIN {exit !(v >= m)}'; then
            max=$valeur
            position=$i
            fi
        done
        nom_disk=$(echo "$DISK_OUT" | awk -v p="$position" 'NR == p {print $1}')
        comm=$(echo "$DISK_OUT" | awk -v p="$position" 'NR == p {print $6}')
        echo -e "->le disque le plus élevé: \n -->$nom_disk  $comm"
    fi
}

Get_Pourcent_CPU
Get_Pourcent_RAM
Get_Pourcent_Disque