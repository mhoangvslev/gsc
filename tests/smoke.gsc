double(n)
{
	return n * 2;
}

// an endon skips what its thread notified before it
rearm()
{
	level notify("rearm");
	level endon("rearm");
	wait 0.05;
	level.rearmed = 1;
}

main()
{
	level.rearmed = 0;
	total = 0;
	for(i = 1; i <= 4; i++)
	{
		total += double(i);
	}
	level thread rearm();
	wait 0.2;
	report(total + level.rearmed);
}
