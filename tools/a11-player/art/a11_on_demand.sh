#!/bin/sh
# a11_on_demand.sh - start the single-process A11 player for the URI that the
# player-domain relay placed in /dev/shmem/a11_launch_uri.
#
# Nothing here touches the stock shell or QNX services; a11_start_player.sh
# replaces only the previous A11 player instance.
cd /accounts/devuser/a11art || exit 1
LOCK=/accounts/devuser/a11art/a11_ondemand.lock
if ! mkdir "$LOCK" 2>/dev/null; then
    exit 0
fi
trap 'rm -rf "$LOCK" 2>/dev/null' EXIT

if [ ! -s /dev/shmem/a11_launch_uri ]; then
    exit 0
fi

# One app at a time: a11_start_player.sh stops any previous player and starts
# a11dispd + the player with the URI already in /dev/shmem/a11_launch_uri.
sh a11_start_player.sh
exit 0
