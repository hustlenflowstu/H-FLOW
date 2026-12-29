#include "../Source/Core/TrackManager.h"

#include <cassert>
#include <iostream>

using hflow::core::TrackManager;

void testInitialCapacity()
{
    TrackManager manager;

    assert(manager.getInitialCapacity() == 32);
    assert(manager.getTrackCount() == 0);

    std::cout << "PASS: Initial capacity\n";
}

void testCreateTracks()
{
    TrackManager manager;

    const auto first = manager.createTrack("Lead Vocal");
    const auto second = manager.createTrack("808 Bass");

    assert(manager.getTrackCount() == 2);
    assert(first != second);

    assert(manager.getTrack(first)->name == "Lead Vocal");
    assert(manager.getTrack(second)->name == "808 Bass");

    std::cout << "PASS: Create and name tracks\n";
}

void testExpandableTracks()
{
    TrackManager manager;

    for (int i = 0; i < 40; ++i)
        manager.createTrack("Audio Track");

    assert(manager.getTrackCount() == 40);

    std::cout << "PASS: Expand beyond 32 tracks\n";
}

void testTrackControls()
{
    TrackManager manager;
    const auto id = manager.createTrack("Main Vocal");

    auto* track = manager.getTrack(id);

    assert(track != nullptr);

    track->volume = 0.8f;
    track->pan = -0.25f;
    track->muted = true;
    track->solo = true;
    track->recordArmed = true;

    assert(track->volume == 0.8f);
    assert(track->pan == -0.25f);
    assert(track->muted);
    assert(track->solo);
    assert(track->recordArmed);

    std::cout << "PASS: Track controls\n";
}

void testRemoveTrack()
{
    TrackManager manager;

    const auto id = manager.createTrack("Drums");

    assert(manager.removeTrack(id));
    assert(manager.getTrackCount() == 0);
    assert(manager.getTrack(id) == nullptr);
    assert(!manager.removeTrack(id));

    std::cout << "PASS: Remove track\n";
}

int main()
{
    testInitialCapacity();
    testCreateTracks();
    testExpandableTracks();
    testTrackControls();
    testRemoveTrack();

    std::cout << "\nAll TrackManager tests passed.\n";
    return 0;
}
