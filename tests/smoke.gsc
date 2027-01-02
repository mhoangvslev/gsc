double(n)
{
	return n * 2;
}

main()
{
	total = 0;
	for(i = 1; i <= 4; i++)
	{
		total += double(i);
	}
	report(total);
}
