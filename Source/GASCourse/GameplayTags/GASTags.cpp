#include "GameplayTags/GASTags.h"

namespace GASTags
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(NoneTag, "GASTags.NoneTag", "NoneTag")

	namespace SetByCaller
	{
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Projectile, "GASTags.SetByCaller.Projectile", "Tag For the Projectile")
	}


	namespace GASAbilities
	{
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Primary, "GASTags.GASAbilities.Primary", "Tag For the Primary")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Secondary, "GASTags.GASAbilities.Secondary", "Tag For the Secondary")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Tertiary, "GASTags.GASAbilities.Tertiary", "Tag For the Tertiary")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(ActivateOnGiven, "GASTags.GASAbilities.ActivateOnGiven",
		                               "Tag For the ActivateOnGiven")

		namespace Enemy
		{
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attack, "GASTags.GASAbilities.Enemy.Attack",
			                               "Tag For the Attack")
		}
	}

	namespace Events
	{
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(KillScore, "GASTags.Events.KillScore", "Tag For the KillScore")

		namespace Player
		{
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(HitReact, "GASTags.Events.Player.HitReact", "Tag For the HitReact")
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(Death, "GASTags.Events.Player.Death", "Tag For the Death")
		}

		namespace Enemy
		{
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(HitReact, "GASTags.Events.Enemy.HitReact", "Tag For the HitReact")
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(EndAttack, "GASTags.Events.Enemy.EndAttack", "Tag For the EndAttack")
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(MeleeTraceHit, "GASTags.Events.Enemy.MeleeTraceHit",
			                               "Tag For the MeleeTraceHit")
		}
	}
}
