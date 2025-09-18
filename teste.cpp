for (size_t i = 0; i < index; i++)
{
    for (size_t j = 0; j < index2; j++)
    {
        if (command == "prc")
        {
            if (operator_bin == ">=")
            {
                if (temp[i].preco >= temp2[j].preco)
                {
                    temp3.push(temp[i]);
                }
            }
            else if (operator_bin == "<=")
            {
                if (temp[i].preco <= temp2[j].preco)
                {
                    temp3.push(temp[i]);
                }
            }
            else if (operator_bin == "==")
            {
                if (temp[i].preco == temp2[j].preco)
                {
                    temp3.push(temp[i]);
                }
            }
        }
        else if (command == "sea")
        {
            if (operator_bin == ">=")
            {
                if (temp[i].seats >= temp2[j].seats)
                {
                    temp3.push(temp[i]);
                }
            }
            else if (operator_bin == "<=")
            {
                if (temp[i].seats <= temp2[j].seats)
                {
                    temp3.push(temp[i]);
                }
            }
            else if (operator_bin == "==")
            {
                if (temp[i].seats == temp2[j].seats)
                {
                    temp3.push(temp[i]);
                }
            }
        }
        else if (command == "sto")
        {
            if (operator_bin == ">=")
            {
                if (temp[i].stops >= temp2[j].stops)
                {
                    temp3.push(temp[i]);
                }
            }
            else if (operator_bin == "<=")
            {
                if (temp[i].stops <= temp2[j].stops)
                {
                    temp3.push(temp[i]);
                }
            }
            else if (operator_bin == "==")
            {
                if (temp[i].stops == temp2[j].stops)
                {
                    temp3.push(temp[i]);
                }
            }
        }
        else if (command == "dur")
        {
            if (operator_bin == ">=")
            {
                if (temp[i].duracao >= temp2[j].duracao)
                {
                    temp3.push(temp[i]);
                }
            }
            else if (operator_bin == "<=")
            {
                if (temp[i].duracao <= temp2[j].duracao)
                {
                    temp3.push(temp[i]);
                }
            }
            else if (operator_bin == "==")
            {
                if (temp[i].duracao == temp2[j].duracao)
                {
                    temp3.push(temp[i]);
                }
            }
        }
    }