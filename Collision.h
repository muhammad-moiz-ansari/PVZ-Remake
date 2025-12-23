#pragma once

class Collision_detecting
{

public:

	Collision_detecting() {}

	//Functions:
	template <class ZOMS,class PLANTS>
	void collision_eating(PLANTS& test_plant, ZOMS& zombie, int& sfx_volume)
	{
			/////////////////////////// eating voices

			if (zombie.isEating && zombie.eatSFX_clock.getElapsedTime().asSeconds() > 0.9)
			{
				zombie.eatSFX.setVolume(sfx_volume);
				zombie.eatSFX.play();
				zombie.eatSFX_clock.restart();
			}

			//////////////////////////// zombie eats plants

				zombie.isEating = true;


			/////////////////////////// pants health deplete

			if (zombie.isEating && test_plant.health_depletion_clock.getElapsedTime().asSeconds() > 1)
			{
				test_plant.health -= 1;
				test_plant.health_depletion_clock.restart();
			}

			/////////////////////// plant dies 

			if (test_plant.health <= 0)
			{
				zombie.isEating = false;
			}

	}
	//////////////////////////////////////////////

	template <class ZOMS>
	void collision_projectile_pea(peashooter& test_plant, ZOMS& zombie, int& sfx_volume)
	{

		if (zombie.position_x > test_plant.position_x && zombie.position_x < 1840)
		{
			test_plant.zombie_present = true;
		}

		else
		{
			test_plant.zombie_present = false;
		}


	if (test_plant.pea_proj.pea_x >= zombie.position_x && test_plant.pea_proj.pea_x <= zombie.position_x + 100)
	{
		zombie.hitSFX.setVolume(sfx_volume);
		zombie.hitSFX.play();
		zombie.health -= 1;
		test_plant.pea_proj.pea_proj_destroy = true;
	}



	if (zombie.health < 0 && zombie.sfx_help)
	{
		zombie.sfx_help = false;
		zombie.deadSFX.setVolume(sfx_volume);
		zombie.deadSFX.play();
	}

	//if (zombie.health > 0)
	//{
	//	test_plant.pea_proj.pea_proj_destroy = false;
	//}


	if (zombie.health <= 0)
	{
		test_plant.zombie_present = false;
//		test_plant.pea_proj.pea_proj_destroy = true;
	}

	}

	template <class ZOMS>
	void collision_projectile_fume(FumeShroom& test_plant, ZOMS& zombie, int& sfx_volume)
	{

		if (zombie.position_x > test_plant.position_x && zombie.position_x < (test_plant.position_x + 700))
		{
			test_plant.zombie_present = true;
		}

		else
		{
			test_plant.zombie_present = false;
		}


		if (test_plant.pea_proj.pea_x >= zombie.position_x && test_plant.pea_proj.pea_x <= zombie.position_x + 100)
		{
			zombie.hitSFX.setVolume(sfx_volume);
			zombie.hitSFX.play();
			zombie.health -= 1;
			test_plant.pea_proj.pea_proj_destroy = true;
		}



		if (zombie.health < 0 && zombie.sfx_help)
		{
			zombie.sfx_help = false;
			zombie.deadSFX.setVolume(sfx_volume);
			zombie.deadSFX.play();
		}


		if (zombie.health <= 0)
		{
			test_plant.zombie_present = false;
		}

	}

	template <class ZOMS>
	void collision_projectile_snow(snow_peashooter& test_plant, ZOMS& zombie, int& sfx_volume)
	{

		if (zombie.position_x > test_plant.position_x && zombie.position_x < 1840)
		{
			test_plant.zombie_present = true;
		}

		else
		{
			test_plant.zombie_present = false;
		}


		if (test_plant.snow_proj.pea_x >= zombie.position_x && test_plant.snow_proj.pea_x <= zombie.position_x + 100)
		{

			zombie.walk_speed = 0.03;

			for(int i=0 ; i<zombie.walk_sprites ; i+=1)
				zombie.walk[i].setColor(Color(300, 255, 255, 255));
			
			for (int i = 0; i < zombie.walk_sprites; i += 1)
				zombie.walk_2[i].setColor(Color(300, 255, 255, 255));

			for (int i = 0; i < zombie.walk_sprites; i += 1)
				zombie.eat[i].setColor(Color(300, 255, 255, 255));

			for (int i = 0; i < zombie.walk_sprites; i += 1)
				zombie.eat_2[i].setColor(Color(300, 255, 255, 255));

//////////////////////////


			zombie.hitSFX.setVolume(sfx_volume);
			zombie.hitSFX.play();
			zombie.health -= 1;
			test_plant.snow_proj.pea_proj_destroy = true;
		}



		if (zombie.health < 0 && zombie.sfx_help)
		{
			zombie.sfx_help = false;
			zombie.deadSFX.setVolume(sfx_volume);
			zombie.deadSFX.play();
		}

		//if (zombie.health > 0)
		//{
		//	test_plant.pea_proj.pea_proj_destroy = false;
		//}


		if (zombie.health <= 0)
		{
			test_plant.zombie_present = false;
			//		test_plant.pea_proj.pea_proj_destroy = true;
		}

	}

	template <class ZOMS>
	void collision_projectile_repeater(peashooter2& test_plant, ZOMS& zombie, int& sfx_volume)
	{


		if (zombie.position_x > test_plant.position_x && zombie.position_x < 1840)
		{
			test_plant.zombie_present = true;
		}

		else
		{
			test_plant.zombie_present = false;
		}


		if (test_plant.pea_proj1.pea_x >= zombie.position_x && test_plant.pea_proj1.pea_x <= zombie.position_x + 100)
		{
			zombie.hitSFX.setVolume(sfx_volume);
			zombie.hitSFX.play();
			zombie.health -= 1;
			test_plant.pea_proj1.pea_proj_destroy = true;
		}


		if (test_plant.pea_proj2.pea_x >= zombie.position_x && test_plant.pea_proj2.pea_x <= zombie.position_x + 100)
		{
			zombie.hitSFX.setVolume(sfx_volume);
			zombie.hitSFX.play();
			zombie.health -= 1;
			test_plant.pea_proj2.pea_proj_destroy = true;
		}


		if (zombie.health < 0 && zombie.sfx_help)
		{
			zombie.sfx_help = false;
			zombie.deadSFX.setVolume(sfx_volume);
			zombie.deadSFX.play();
		}

		//if (zombie.health > 0)
		//{
		//	test_plant.pea_proj.pea_proj_destroy = false;
		//}


		if (zombie.health <= 0)
		{
			test_plant.zombie_present = false;
//			test_plant.pea_proj1.pea_proj_destroy = true;
		}

	}

	template <class ZOMS>
	void collision_projectile_cattail(Cattail& test_plant, ZOMS& zombie, int& sfx_volume)
	{

		///////////
		test_plant.pea_proj.zomX = zombie.position_x;
		test_plant.pea_proj.zomY = zombie.position_y;
		///////////

		if (zombie.position_x >= 480 && zombie.position_x <= 1840)
		{
			test_plant.zombie_present = true;
		}

		else
		{
			test_plant.zombie_present = false;
		}


		if (
			(test_plant.pea_proj.pea_x >= zombie.position_x + 20 && test_plant.pea_proj.pea_x <= zombie.position_x + 40) &&
			(test_plant.pea_proj.pea_y >= zombie.position_y + 50 && test_plant.pea_proj.pea_y <= zombie.position_y + 100)
			)

		{
			zombie.hitSFX.setVolume(sfx_volume);
			zombie.hitSFX.play();
			zombie.health -= 2;
			test_plant.pea_proj.pea_proj_destroy = true;
		}


		if (zombie.health < 0 && zombie.sfx_help)
		{
			zombie.sfx_help = false;
			zombie.deadSFX.setVolume(sfx_volume);
			zombie.deadSFX.play();
		}


		if (zombie.health <= 0)
		{
			test_plant.zombie_present = false;
//			zombie.nearest = false;
		}

	}

	template <class ZOMS>
	void collision_cherry(Cherry& lev_cherry,ZOMS& zombie, int&sfx_volume)
	{
		if (
			(zombie.position_x < lev_cherry.position_x + 200 && zombie.position_x > lev_cherry.position_x - 200) &&
			(zombie.position_y < lev_cherry.position_y + 200 && zombie.position_y > lev_cherry.position_y - 200)
			&& zombie.position_x < 1999
			)
		{
			zombie.cherry_burn = true;
			zombie.health = 0;
		}
	
	}

	template <class ZOMS>
	void collision_blover(Blover& lev_cherry, ZOMS& zombie, int& sfx_volume)
	{
		if (
			(zombie.inAir && zombie.position_x < 1999)
			)
		{
			zombie.position_x += 3;
		}

	}

	///////////////////////////////////////////////
	template <class ZOMS>
	void collision_mower(Mower& mow, ZOMS& zombie)
	{

		if (mow.position_x >= zombie.position_x && mow.position_x <= zombie.position_x + 30)
		{
			mow.isActivate = true;
			zombie.health = 0;
		}
	}

	//////////////////////////////////////////////
	template <class ZOMS>
	void death_check(ZOMS& zombies,bool* heartBool)
	{
		if (zombies.position_x <= 320 && heartBool[0])
		{
			heartBool[0] = false;
			zombies.position_x = 2200;
		}

		else if (zombies.position_x <= 320 && !heartBool[0])
		{
			heartBool[1] = false;
			zombies.position_x = 2200;
		}
	}

};

