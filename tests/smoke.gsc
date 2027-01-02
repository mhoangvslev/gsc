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

// an endon goes away when the function that declared it returns
scoped()
{
	level endon("scope_done");
}

leaves()
{
	scoped();
	level notify("scope_done");
	wait 0.05;
	level.scoped = 1;
}

// ! takes a float, as stock scripts do
notfloat()
{
	x = 0.0;
	if(!x)
		level.notfloat = 1;
}

// a wait ends in the update that completes it, not the one after
ticker()
{
	for(;;)
	{
		wait 0.05;
		level.ticks++;
	}
}

main()
{
	level.rearmed = 0;
	level.ticks = 0;
	level.notfloat = 0;
	level.scoped = 0;
	total = 0;
	for(i = 1; i <= 4; i++)
	{
		total += double(i);
	}
	level thread rearm();
	level thread ticker();
	level thread notfloat();
	level thread leaves();
	wait 0.2;
	report(total + level.rearmed + level.scoped + level.notfloat + level.ticks);
}
