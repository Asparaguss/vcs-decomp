// processObjective_08ac811c: the per-frame objective state machine of a ped
// (ai\peds\objectivefunctions.cpp in the original, by its assert string).
// NOT A MATCH YET (profile gp, flags -O2 -g -G8): 5302 of 5352 instructions agree exactly, 5344 once
// stack offsets are masked. The local `group` in case 52 is a stand-in for an unidentified value of the
// original (which re-reads self->group there); see manifest.json.
// ped_objective.hpp is generated; the names with an address suffix are working names.
#include "ped_objective.hpp"

extern "C" void processObjective_08ac811c(Ped* self)
{
    if ((self->flags1d0 & 8) && (leaf_08906de4(self) || self->state == 0x37)) {
        clearTarget_08ac7c60(self);
        self->flags1d0 &= ~8;
    }
    updateFromLeader_088829f8(self);

        if (!((self->objective != 0 || (self->state == 0x25 && self->leader == 0))
              && (leaf_08906de4(self) || self->state == 0x37 || self->state == 0x33 || self->state == 0x32)))
            return;

        Vec offset;
        Vec targetPosition;
        Vec ownPosition;

        if (isInVehicle(self)) {
            if (self->vehicle) {
                ownPosition = self->vehicle->position;
            } else {
                if (readWord_08ac7a48(self) == 0x11 || readWord_08ac7a48(self) == 0x12)
                    call_089aa5b8(self);
                empty_08910bdc(self, 0);
                return;
            }
        } else {
            ownPosition = member_08ac7670(self);
        }

        if (readWord_08ac8054(self)) {
            if (isInVehicle(readWord_08ac8054(self)) && member_08ac79d4(readWord_08ac8054(self)) != 0x3c
                && readWord_08ac7c50(readWord_08ac8054(self))) {
                targetPosition = member_08ac7670(readWord_08ac7c50(readWord_08ac8054(self)));
            } else {
                targetPosition = member_08ac7670(readWord_08ac8054(self));
            }
            offset = vecSub_08ac7474(targetPosition, ownPosition);
        } else if (readWord_08ac7c58(self)) {
            targetPosition = member_08ac7670(readWord_08ac7c58(self));
            offset = vecSub_08ac7474(targetPosition, ownPosition);
        }

        switch (readWord_08ac7a48(self)) {
        case 21:
            if (readWord_08ac79cc(self)) {
                if (member_08ac79d4(self) != 0x10)
                    call_088e76d4(self, readWord_08ac79cc(self));
            } else {
                setFlag_08ac7a14(self, true);
                restoreObjective_08ac7f64(self);
            }
            break;
        case 35:
        case 36:
            if (isInVehicle(self)) {
                setFlag_08ac7a14(self, true);
                restoreObjective_08ac7f64(self);
            } else if (readWord_08ac76dc() > self->timer6d8) {
                Vehicle* closest = 0;
                float closestDistance = D_08bae92c * 50.0f;
                void* found[8];
                short count;
                Vec gap;
                findInRange_08899758(Vec(member_08ac7670(self)), closestDistance, true, &count, 6, found, false, true,
                                     false, false, false, false);
                for (short i = 0; i < count; i++) {
                    Vehicle* other = (Vehicle*)found[i];
                    if (readWord_08ac7a48(self) != 0x24 && ((Ped*)other)->kind264 == 2)
                        continue;
                    if (!(vecLength_08ac75c0(member_08ac7930(other)) <= 0.1f && call_08b01088(other, self)))
                        continue;
                    gap = vecSub_08ac7474(member_08ac7670(self), member_08ac7670(other));
                    if (vecLength_08ac75c0(gap) < closestDistance) {
                        closestDistance = vecLength_08ac75c0(gap);
                        closest = other;
                    }
                }
                if (closest) {
                    assignTask_08acd698(self, 0x12, closest);
                } else {
                    restoreObjective_08ac7f64(self);
                    applyFirst_08a08ae0(self);
                    break;
                }
                self->timer6d8 = readWord_08ac76dc() + 5000;
            }
            break;
        case 32:
            if (!call_08908c10(self, self->model, 0xf)) {
                if (readWord_08ac80bc(self) < readWord_08ac76dc()) {
                    say_08860424(self, 0x88);
                    call_089088f4(self, self->model, 0, 0xf, 4.0f);
                    writeWord_08ac80c4(self, readWord_08ac76dc() + 2000);
                }
            }
            break;
        case 6:
            if (!isInVehicle(self))
                writeWord_08ac7a50(self, 0);
            else
                call_08908d60(self, 0x37);
            break;
        case 1:
            if (member_08ac79d4(self) == 0x37) {
                writeWord_08ac7a50(self, 0);
            } else {
                call_0890905c(self);
                if (self->group) {
                    if (self->timer6dc && readWord_08ac76dc() > self->timer6dc) {
                        detachRegistered(registry_08a01528(), self, self->group);
                        self->timer6dc = 0;
                    }
                } else {
                    writeWord_08ac7a50(self, 0);
                    writeWord_0890be50(self, 1);
                }
            }
            break;
        case 2:
            if (!readWord_08ac8054(self)) {
                writeWord_08ac7a50(self, 0);
                call_0890a728(self, randomRange_08ac7830(0, 8));
            } else if (readWord_08ac7a0c(readWord_08ac8054(self)) == 6
                       && member_08ac79d4(readWord_08ac8054(self)) == 0x3a) {
                writeWord_08ac7a50(self, 0);
                call_0890a728(self, randomRange_08ac7830(0, 8));
                call_0890fc94(self, 0);
            }
            break;
        case 48:
            call_0890905c(self);
            if (self->group) {
                if (D_08bb3c38 < 0.2f)
                    call_08a02ec8(registry_08a01528(), self, self->group, 0);
            }
            break;
        case 54: {
            call_0890905c(self);
            Vehicle* groupVehicle = leaf_08a03c9c(registry_08a01528(), readWord_08ac8104(self->group));
            if (self->group && readWord_08ac80b4(self) != 0x13 && groupVehicle && readWord_08ac7970(groupVehicle)
                && keepPed(readWord_08ac7970(groupVehicle))) {
                int time = 5000;
                call_0892f140(self, 0x13, &time, 0, 0);
            } else if (self->group) {
                Vehicle* ride = leaf_08a03c9c(registry_08a01528(), readWord_08ac8104(self->group));
                if (ride) {
                    if (readFloat_08ac7938(ride) > readFloat_08ac76e4() * 0.01f * 5.0f) {
                        call_08a02ec8(registry_08a01528(), self, self->group, 0);
                    } else if (!readWord_08ac7970(ride)
                               || (readWord_08ac7970(ride) && !keepPed(readWord_08ac7970(ride)))
                               || (readWord_08ac7970(ride) && member_08ac79d4(readWord_08ac7970(ride)) == 0x41)
                               || (readWord_08ac7970(ride) && member_08ac79d4(readWord_08ac7970(ride)) == 0x3a)) {
                        call_08a02ec8(registry_08a01528(), self, self->group, 0);
                    } else if (ride->flags26a & 0x20) {
                        if (field_08ac7794(ride) == 5) {
                            call_08a02ec8(registry_08a01528(), self, self->group, 0);
                            return;
                        }
                    } else {
                        call_08a02ec8(registry_08a01528(), self, self->group, 0);
                        return;
                    }
                }
            }
            break;
        }
        case 52:
            call_0890905c(self);
            {
            if (self->group) {
                Group* group = self->group;
                int minX = larger_08ac74d0(larger_08ac74d0(0, smaller_08ac74a8(49, int((member_08ac7670(self).x - 10.0f) / 80.0f + 30.0f))), 0);
                int minY = larger_08ac74d0(larger_08ac74d0(0, smaller_08ac74a8(49, int((member_08ac7670(self).y - 10.0f) / 80.0f + 25.0f))), 0);
                int maxX = smaller_08ac74a8(larger_08ac74d0(0, smaller_08ac74a8(49, int((member_08ac7670(self).x + 10.0f) / 80.0f + 30.0f))), 49);
                int maxY = smaller_08ac74a8(larger_08ac74d0(0, smaller_08ac74a8(49, int((member_08ac7670(self).y + 10.0f) / 80.0f + 25.0f))), 49);
                int y = minY;
                Vehicle* nearest = 0;
                float nearestDistance = 100.0f;
                for (; y <= maxY; y++) {
                    for (int x = minX; x <= maxX; x++) {
                        ListNode* node = readWord_08ac77a4(member_08ac77ac(sectorAt_08ac77c4(x, y, assertFile_08b837e0, 1271)));
                        while (node) {
                            Vehicle* vehicle = readWord_08ac810c(node);
                            node = readWord_08ac8114(node);
                            if (field_08ac7764(vehicle) == 2 && (vehicle->flags266 & 2)
                                && vecLengthSquared_08ac75f8(member_08ac7930(vehicle)) < 0.000025f) {
                                float distance = vecLengthSquared_08ac75f8(vecSub_08ac7474(member_08ac7670(self), member_08ac7670(vehicle)));
                                if (distance < nearestDistance) {
                                    nearestDistance = distance;
                                    nearest = vehicle;
                                }
                            }
                        }
                    }
                }
                if (nearest) {
                    if (call_08b021b0(nearest) < nearest->seats - 1) {
                        call_08a02ec8(registry_08a01528(), self, group, 0);
                        assignTask_08acd698(self, 0x11, nearest);
                        self->flags1cc |= 0x40000;
                        self->flags1d4 |= 0x40;
                        Ped* player = playerState();
                        if (call_08b00a50(nearest, player) || call_08b00b68(nearest, player))
                            self->flags1d4 |= 0x1000;
                    } else {
                        assignAction_08acd4bc(self, 1);
                    }
                }
            }
            }
            break;
        case 3:
            if (readWord_08ac76dc() > self->timer6c0) {
                if (isInVehicle(self) && readWord_08ac7c50(self)) {
                    assignTask_08acd698(self, 0x10, readWord_08ac7c50(self));
                    self->flags1cc |= 0x8000;
                } else if (member_08ac79d4(self) != 8) {
                    Vec2 flat;
                    flat = member_08ac7670(self);
                    call_0890b0a8(self, flat, 10000);
                    self->flags1c8 |= 0x40000000;
                    clearWord_0890ff64(self);
                }
            }
            break;
        case 34:
            if (readWord_08ac7c58(self) && member_08ac79d4(self) != 0x1d && member_08ac79d4(self) != 9
                && member_08ac79d4(self) != 0x14)
                call_0890c604(self, readWord_08ac7c58(self), 0);
            break;
        case 31:
            if (readWord_08ac7c58(self)) {
                if (readWord_08ac76dc() < self->timer6dc) {
                    if (member_08ac79d4(self) != 0x1c && member_08ac79d4(self) != 9)
                        call_0890c604(self, readWord_08ac7c58(self), 0);
                } else if (!isInVehicle(self)) {
                    assignAction_08acd4bc(self, 0);
                    call_0890a728(self, random16_08ac7810() % 8);
                    self->timer6dc = readWord_08ac76dc() + 10000;
                    if (leaf_08906de4(self))
                        call_08910a24(self, 0);
                }
            } else {
                restoreObjective_08ac7f64(self);
                applyFirst_08a08ae0(self);
                if (leaf_08906de4(self))
                    call_08910a24(self, 0);
            }
            break;
        case 51:
            if (readWord_08ac8054(self)) {
                if (readWord_08ac76dc() > self->timer6dc)
                    setFlag_08ac7a14(self, true);
            } else {
                setFlag_08ac7a14(self, true);
            }
            break;
        case 7:
            call_08908d60(self, 0x37);
            break;
        case 30:
            if (!call_08a08974(self, 1.0f)) {
                call_0890aa84(self, Vec(self->seekPosition), 0.8f);
            } else if (call_08a08884(self) != -1) {
                self->seekPosition = call_08ab4d44(call_08a08884(self));
            } else {
                self->flags1cc |= 0x80;
                setFlag_08ac7a14(self, true);
            }
            break;
        case 17:
            if (member_08ac79d4(self) == 0x11)
                break;
            if (readWord_08ac7c58(self)) {
                if (!isInVehicle(self) && call_08b021b0(readWord_08ac7c58(self)) >= readWord_08ac7c58(self)->seats) {
                    restoreObjective_08ac7f64(self);
                    applyFirst_08a08ae0(self);
                    if (leaf_08906de4(self))
                        call_08910a24(self, 0);
                    break;
                }
                if (self->previousObjective == 0x20 && !(((Car*)readWord_08ac7c58(self))->flags675 & 8)) {
                    restoreObjective_08ac7f64(self);
                    clearTarget_08ac7c60(self);
                    call_0890a728(self, random16_08ac7810() % 8);
                    self->flags1c8 &= ~0x4000;
                    break;
                }
                if (self->timer6dc && readWord_08ac76dc() > self->timer6dc) {
                    if (member_08ac79d4(self) != 0x3d && member_08ac79d4(self) != 0x3b) {
                        bool found = false;
                        if (!(self->flags1d4 & 0x10000) && !call_08afef7c(readWord_08ac7c58(self), 0)
                            && !(readWord_08ac7c58(self)->doorFlags & 4)) {
                            found = true;
                            writeHalf_08ac80f4(self, 8);
                        } else if (!(self->flags1d4 & 0x20000)) {
                            if (!call_08afef7c(readWord_08ac7c58(self), 1) && !(readWord_08ac7c58(self)->doorFlags & 2)) {
                                found = true;
                                writeHalf_08ac80f4(self, 11);
                            } else if (!call_08afef7c(readWord_08ac7c58(self), 2)
                                       && !(readWord_08ac7c58(self)->doorFlags & 8)) {
                                found = true;
                                writeHalf_08ac80f4(self, 9);
                            }
                        }
                        for (int seat = 2; seat < readWord_08ac7c58(self)->seats; seat++) {
                            if (!call_08afef7c(readWord_08ac7c58(self), seat) && !(readWord_08ac7c58(self)->doorFlags & 4)) {
                                found = true;
                                writeHalf_08ac80f4(self, 8);
                            }
                        }
                        if (found) {
                            Vec doorPosition;
                            doorPosition = call_089b16e4(readWord_08ac7c58(self), readHalf_08ac80ec(self), self);
                            setPosition_08ac7654(self, doorPosition);
                            call_089a95b8(self, readWord_08ac7c58(self), readHalf_08ac80ec(self), 0);
                        }
                    }
                    self->timer6dc = 0;
                }
            }
        case 18:
            if (readWord_08ac7c58(self) && !isInVehicle(self)) {
                if (entityKind_08ac7750(readWord_08ac7c58(self)))
                    break;
                if (readWord_08ac76dc() < self->timer6c0) {
                    writeWord_0890be50(self, 1);
                    break;
                }
                if (leaf_08906de4(self) && member_08ac79d4(self) != 0x11 && member_08ac79d4(self) != 0x10
                    && member_08ac79d4(self) != 0x16) {
                    if (self->previousObjective == 9) {
                        if (vecLength_08ac75c0(offset) < 20.0f) {
                            restoreObjective_08ac7f64(self);
                            applyFirst_08a08ae0(self);
                            return;
                        }
                        if (readWord_08ac7a48(self) == 0x12) {
                            if (readWord_08ac7970(readWord_08ac7c58(self)) && !keepPed(self)
                                && readWord_08ac7a48(readWord_08ac7970(readWord_08ac7c58(self))) == 9
                                && readWord_08ac7970(readWord_08ac7c58(self)) != readWord_08ac8054(self)) {
                                assignTask_08acd698(self, 0x11, readWord_08ac7c58(self));
                                readWord_08ac7c58(self)->flags267 &= ~0x10;
                            }
                        }
                    } else {
                        if (readWord_08ac7c58(self) && readWord_08ac7970(readWord_08ac7c58(self))
                            && readWord_08ac7a48(self) != 0x11 && readWord_08ac7970(readWord_08ac7c58(self))
                            && readWord_08ac7a0c(readWord_08ac7970(readWord_08ac7c58(self))) == readWord_08ac7a0c(self)
                            && (readWord_08ac80fc(self) != 2
                                || readWord_08ac80fc(readWord_08ac7970(readWord_08ac7c58(self))) != 1)) {
                            assignTask_08acd698(self, 0x11, readWord_08ac7c58(self));
                            readWord_08ac7c58(self)->flags267 &= ~0x10;
                        }
                    }
                    if (call_08b00d78(readWord_08ac7c58(self)) && readWord_08ac7978(readWord_08ac7c58(self)) != 6) {
                        restoreObjective_08ac7f64(self);
                        applyFirst_08a08ae0(self);
                        return;
                    }
                    if (readWord_08ac7978(readWord_08ac7c58(self)) == 1 && member_08ac79d4(self) != 0x19) {
                        call_089a9810(self, readWord_08ac7c58(self));
                    } else if (member_08ac79d4(self) != 0x18) {
                        call_0890c604(self, readWord_08ac7c58(self), 0);
                    }
                    if (readWord_08ac7a04(self) == 1 && !(self->flags1c8 & 0x10000))
                        writeWord_0890be50(self, 4);
                    if (readWord_08ac7c58(self) && readWord_08ac7c58(self)->health > 0.0f) {
                        offset = vecSub_08ac7474(member_08ac7670(readWord_08ac7c58(self)), member_08ac7670(self));
                        if (!isInVehicle(self) && vecLength_08ac75c0(offset) > D_08bae92c * 50.0f) {
                            if (!readWord_08ac7970(readWord_08ac7c58(self)) && !call_08ad0530(readWord_08ac7c58(self))
                                && !call_08ad0530(self))
                                call_08a0cad4(self, readWord_08ac7c58(self));
                            if (readWord_08ac80fc(self) == 2 && self->previousObjective != 9
                                && (!keepPed(self) || controllerForPlayer(0)->field9a != 0)) {
                                call_0890905c(self);
                                writeWord_0890be50(self, 1);
                            } else {
                                restoreObjective_08ac7f64(self);
                                applyFirst_08a08ae0(self);
                                if (leaf_08906de4(self))
                                    call_08910a24(self, 0);
                            }
                        }
                    } else if (!isInVehicle(self)) {
                        restoreObjective_08ac7f64(self);
                        applyFirst_08a08ae0(self);
                        if (leaf_08906de4(self))
                            call_08910a24(self, 0);
                    }
                }
            } else {
                if (isInVehicle(self) && readWord_08ac7c50(self) != readWord_08ac7c58(self)) {
                    call_089ac664(self, readWord_08ac7c50(self), 0);
                } else if (member_08ac79d4(self) != 0x11) {
                    self->flags1cc |= 0x80;
                    setFlag_08ac7a14(self, true);
                }
            }
            break;
        case 41:
            if (!isInVehicle(self)) {
                if (member_08ac79d4(self) != 9 && readWord_08ac7c58(self)) {
                    restoreObjective_08ac7f64(self);
                    call_0890b27c(self, readWord_08ac7c58(self), 6000);
                }
                break;
            }
        case 16:
            if (readWord_08ac76dc() > self->timer6c0) {
                Ped* player = playerState();
                bool leave = false;
                bool finished = false;
                if (player == self) {
                    if (isInVehicle(self) && readWord_08ac7c50(self)) {
                        if (!call_0898d2d8(controllerForPlayer(0))) {
                            leave = true;
                        } else if (readWord_08ac7970(readWord_08ac7c50(self)) != self
                                   && !call_08b00a50(readWord_08ac7c50(self), self)) {
                            leave = true;
                        }
                        if (!leave)
                            finished = true;
                    } else {
                        finished = true;
                    }
                } else {
                    if (isInVehicle(self) && readWord_08ac7c50(self)) {
                        if (readWord_08ac7a0c(self) == 6 && readWord_08ac7978(readWord_08ac7c50(self)) != 1) {
                            Vec speed(member_08ac7930(readWord_08ac7c50(self)));
                            speed.z = 0.0f;
                            if (vecLengthSquared_08ac75f8(speed) < 0.000025f)
                                leave = true;
                        } else {
                            leave = true;
                        }
                    } else {
                        finished = true;
                    }
                }
                if (leave) {
                    if (member_08ac79d4(self) != 0x3f && member_08ac79d4(self) != 0x3c && member_08ac79d4(self) != 0x35) {
                        if (readWord_08ac7978(readWord_08ac7c50(self)) == 1)
                            call_089ad800(self, readWord_08ac7c50(self));
                        else
                            call_089ac664(self, readWord_08ac7c50(self), 0);
                    }
                } else if (finished) {
                    restoreObjective_08ac7f64(self);
                }
            }
            if (call_088634f8() && currentVehicle() && call_08b00a50(currentVehicle(), self) && self->timer6c0)
                self->timer6c0 = 0;
            break;
        case 38:
            if (readWord_08ac76dc() > self->timer6c0 && isInVehicle(self) && readWord_08ac7c50(self)
                && member_08ac79d4(self) != 0x3f && member_08ac79d4(self) != 0x3c && member_08ac79d4(self) != 0x35) {
                if (readWord_08ac7978(readWord_08ac7c50(self)) == 1) {
                    call_089ad800(self, readWord_08ac7c50(self));
                } else if (readWord_08ac7c50(self)->flags266 & 2) {
                    call_089ac664(self, readWord_08ac7c50(self), 0);
                } else {
                    int door = 10;
                    if (readWord_08ac7970(readWord_08ac7c50(self)) == self)
                        door = 10;
                    else if (call_08afef7c(readWord_08ac7c50(self), 0) == self)
                        door = 8;
                    else if (call_08afef7c(readWord_08ac7c50(self), 1) == self)
                        door = 11;
                    else if (call_08afef7c(readWord_08ac7c50(self), 2) == self)
                        door = 9;
                    call_089ae4f4(self, readWord_08ac7c50(self), door, 0);
                }
            }
            break;
        case 10:
        case 11:
            if (isInVehicle(self) == true && readWord_08ac7c50(self)) {
                if (member_08ac79d4(self) == 0x37)
                    assignTask_08acd698(self, 0x10, readWord_08ac7c50(self));
                break;
            }
            if (member_08ac79d4(self) != 9
                && !flag4_08ac7998(entry_08ac7988(actionTable, self->stance()->action()))) {
                if (readWord_08ac7a48(self) == 11)
                    call_0890b27c(self, readWord_08ac8054(self), 0);
                else
                    call_0890b27c(self, readWord_08ac8054(self), 6000);
                self->flags1c8 |= 0x40000000;
                clearWord_0890ff64(self);
                if (self->field554 == D_08bb3b04->fieldA4)
                    self->flags1d4 |= 0x10;
            }
            break;
        case 28:
            if (readWord_08ac8054(self)) {
                call_08909a64(self, readWord_08ac8054(self), 1, 0, 0);
                self->lookTarget = readWord_08ac8054(self);
                if (self->lookTarget)
                    addActorReference(self->lookTarget, &self->lookTarget);
                self->timer6c8 = self->timer6d0;
                call_0890932c(self);
                if (vecLength_08ac75c0(offset) < 20.0f) {
                    if (readWord_08ac76dc() > self->timer6d0) {
                        if (member_08ac79d4(self) == 7 || vecLength_08ac75c0(offset) < 2.0f) {
                            call_088e76d4(self, readWord_08ac8054(self));
                            call_0890a5bc(self, randomRange_08ac7830(500, 1500));
                        } else {
                            call_0890aed8(self, readWord_08ac8054(self), 1.0f);
                        }
                        call_0890a484(self, 1000);
                    }
                } else {
                    restoreObjective_08ac7f64(self);
                }
            } else {
                restoreObjective_08ac7f64(self);
            }
            break;
        case 4:
            offset = vecSub_08ac7474(self->guardPosition, member_08ac7670(self));
            if (readWord_08ac8054(self)) {
                call_08909a64(self, readWord_08ac8054(self), 1, 0, 0);
                self->lookTarget = readWord_08ac8054(self);
                if (self->lookTarget)
                    addActorReference(self->lookTarget, &self->lookTarget);
                call_0890932c(self);
            }
            if (vecLength_08ac75c0(offset) > self->guardRadius * 2.0f) {
                call_0890aa84(self, Vec(self->guardPosition), self->guardRadius);
            } else if (!readWord_08ac8054(self) || member_08ac79d4(readWord_08ac8054(self)) == 0x3a) {
                if (readWord_08ac76dc() > self->timer6c8) {
                    int threat = call_0891826c(self);
                    call_089092dc(self, randomRange_08ac7830(0, 1000) + 500);
                    if ((threat == 0x100000 || (threat == 0x800000 && readWord_089101a4(self)) || readWord_089101a4(self))
                        && field_08ac7764(readWord_089101a4(self)) == 3)
                        assignTask_08acd698(self, 8, readWord_089101a4(self));
                }
            } else {
                if (vecLength_08ac75c0(offset) > self->guardRadius)
                    call_0890aa84(self, Vec(self->guardPosition), self->guardRadius);
                else
                    call_0890905c(self);
            }
            break;
        case 23: {
            offset = vecSub_08ac7474(self->seekPosition, member_08ac7670(self));
            offset.z = 0.0f;
            if (isInVehicle(self) == true && readWord_08ac7c50(self)) {
                call_08b0dd44(readWord_08ac7c50(self), &self->seekPosition);
                call_08b4214c(readWord_08ac7c50(self));
                if (vecLengthSquared_08ac75f8(offset) < 400.0f) {
                    writeByte_08ac7968(&readWord_08ac7c50(self)->autoPilot, 0);
                    storeObjective_08ac7e98(self, 0x17);
                    assignTask_08acd698(self, 0x10, readWord_08ac7c50(self));
                }
                break;
            }
            if (vecLength_08ac75c0(offset) > 50.0f) {
                if (!readWord_08ac7c50(self)) {
                    float closestDistance = 3600.0f;
                    void* found[8];
                    Vec gap;
                    short count;
                    findInRange_08899758(Vec(member_08ac7670(self)), 25.0f, true, &count, 6, found, false, true, false,
                                         false, false, false);
                    Vehicle* closest = 0;
                    for (short i = 0; i < count; i++) {
                        Vehicle* other = (Vehicle*)found[i];
                        gap = vecSub_08ac7474(member_08ac7670(other), member_08ac7670(self));
                        if (vecLengthSquared_08ac75f8(gap) < closestDistance
                            && readWord_08ac7c50(readWord_08ac8054(self)) != other) {
                            closest = other;
                            closestDistance = vecLengthSquared_08ac75f8(gap);
                        }
                    }
                    call_08910a24(self, closest);
                    if (readWord_08ac7c50(self)) {
                        writeByte_08ac7968(&readWord_08ac7c50(self)->autoPilot, 0);
                        assignTask_08acd698(self, 0x12, readWord_08ac7c50(self));
                    }
                } else {
                    writeByte_08ac7968(&readWord_08ac7c50(self)->autoPilot, 0);
                }
                break;
            }
        }
        case 39:
        case 40:
        case 43:
        case 44:
        case 45:
        case 53: {
            if (readWord_08ac76dc() > self->timer6dc) {
                self->timer6dc = 0;
                if (self->group)
                    call_08a02ec8(registry_08a01528(), self, self->group, 0);
                return;
            }
            if (self->flags1cc & 0x20)
                call_0890b488(self);
            offset = vecSub_08ac7474(self->seekPosition, member_08ac7670(self));
            offset.z = 0.0f;
            if (readWord_08ac7a48(self) == 0x2d) {
                if (readWord_08ac7a04(self) == 4 && vecLengthSquared_08ac75f8(offset) < 4.0f) {
                    writeWord_0890be50(self, 2);
                    self->flags1c8 &= ~0x4000;
                }
                if (D_08bb3c38 < 0.2f && self->group) {
                    call_08a02ec8(registry_08a01528(), self, self->group, 0);
                    return;
                }
            } else if (readWord_08ac7a48(self) == 0x35) {
                if (readWord_08ac7a04(self) == 4 && vecLengthSquared_08ac75f8(offset) < 16.0f) {
                    writeWord_0890be50(self, 2);
                    self->flags1c8 &= ~0x4000;
                }
                Vehicle* ride = leaf_08a03c9c(registry_08a01528(), readWord_08ac8104(self->group));
                if (ride) {
                    if (readFloat_08ac7938(ride) > readFloat_08ac76e4() * 0.01f * 5.0f) {
                        call_08a02ec8(registry_08a01528(), self, self->group, 0);
                        return;
                    }
                    if (!readWord_08ac7970(ride)
                        || (readWord_08ac7970(ride) && !keepPed(readWord_08ac7970(ride)))
                        || (readWord_08ac7970(ride) && member_08ac79d4(readWord_08ac7970(ride)) == 0x41)
                        || (readWord_08ac7970(ride) && member_08ac79d4(readWord_08ac7970(ride)) == 0x3a)) {
                        call_08a02ec8(registry_08a01528(), self, self->group, 0);
                        return;
                    }
                    if (ride->flags26a & 0x20) {
                        if (field_08ac7794(ride) == 5) {
                            call_08a02ec8(registry_08a01528(), self, self->group, 0);
                            return;
                        }
                    } else {
                        call_08a02ec8(registry_08a01528(), self, self->group, 0);
                        return;
                    }
                }
            }
            if (vecLengthSquared_08ac75f8(offset) <= readFloat_08ac80ac(self) * readFloat_08ac80ac(self)) {
                if (!(self->flags1d0 & 0x4000)) {
                    float turn = readFloat_08ac80d4(self) - self->heading2a0;
                    float sine = sine_08ac74f4(turn);
                    if (sine > 0.0f) {
                        float cosine = cosine_08ac7518(turn);
                        if (cosine > 0.0f) {
                            float angle = arcSine_08ac753c(sine);
                            self->heading2a0 = readFloat_08ac80d4(self) - angle;
                        } else {
                            float angle = arcCosine_08ac7564(cosine);
                            self->heading2a0 = readFloat_08ac80d4(self) - angle;
                        }
                    } else if (sine <= 0.0f) {
                        float cosine = cosine_08ac7518(turn);
                        if (cosine > 0.0f) {
                            float angle = arcSine_08ac753c(sine);
                            self->heading2a0 = readFloat_08ac80d4(self) - angle;
                        } else {
                            float angle = -arcCosine_08ac7564(cosine);
                            self->heading2a0 = readFloat_08ac80d4(self) - angle;
                        }
                    }
                    writeFloat_08ac80dc(self, self->heading2a0);
                    writeFloat_08ac80e4(self, 3.5f);
                    self->flags1d0 |= 0x4000;
                    self->flags1d0 &= ~0x8000;
                }
                if (absolute_08ac7590(readFloat_08ac80d4(self) - self->heading2a0) < self->headingTolerance
                    || absolute_08ac7590(readFloat_08ac80d4(self) - self->heading2a0 + 6.2831855f) < self->headingTolerance
                    || absolute_08ac7590(readFloat_08ac80d4(self) - self->heading2a0 - 6.2831855f) < self->headingTolerance) {
                    writeFloat_08ac80dc(self, readFloat_08ac80d4(self));
                    self->flags1d0 &= ~0x4000;
                    self->flags1cc |= 0x80;
                    setFlag_08ac7a14(self, true);
                    call_0890d7c0(self);
                    promoteRegistered(registry_08a01528(), self, self->group);
                    if (queryRegistered(registry_08a01528(), self, self->group)) {
                        if (readWord_08ac7a48(self) == 0x27) {
                            if (self->flags1d0 & 0x8000) {
                                clearTarget_08ac7c60(self);
                                call_0892f140(self, 0x16, 0, 0, 0);
                            } else {
                                clearTarget_08ac7c60(self);
                                call_0892f140(self, 0x15, 0, 0, 0);
                            }
                        } else if (readWord_08ac7a48(self) == 0x28) {
                            clearTarget_08ac7c60(self);
                            call_0892f140(self, 0x19, 0, 0, 0);
                        } else if (readWord_08ac7a48(self) == 0x2b) {
                            clearTarget_08ac7c60(self);
                            assignAction_08acd4bc(self, 0x34);
                        } else if (readWord_08ac7a48(self) == 0x2c) {
                            clearTarget_08ac7c60(self);
                            self->previousObjective = 0;
                            assignAction_08acd4bc(self, 1);
                            self->timer6dc = readWord_08ac76dc() + self->group->duration();
                        } else if (readWord_08ac7a48(self) == 0x2d) {
                            self->previousObjective = 0;
                            assignAction_08acd4bc(self, 0x30);
                        } else if (readWord_08ac7a48(self) == 0x35) {
                            self->previousObjective = 0;
                            assignAction_08acd4bc(self, 0x36);
                        }
                    } else {
                        self->previousObjective = 0;
                        assignAction_08acd4bc(self, 1);
                        self->timer6dc = 0;
                    }
                } else {
                    writeWord_0890be50(self, 1);
                }
            } else {
                if (readWord_08ac76dc() > self->timer818 || member_08ac79d4(self) != 6) {
                    empty_08ac763c(&self->seekPosition);
                    call_08910218(self, &self->seekPosition);
                    call_0890aa84(self, self->routePoint_08910074(), readFloat_08ac80ac(self));
                }
            }
            return;
        }
        case 24:
        case 25:
        case 49: {
            if (isInVehicle(self) == true && readWord_08ac7c50(self)) {
                assignTask_08acd698(self, 0x10, readWord_08ac7c50(self));
                break;
            }
            offset = vecSub_08ac7474(self->seekPosition, member_08ac7670(self));
            offset.z = 0.0f;
            if (vecLengthSquared_08ac75f8(offset) > readFloat_08ac80ac(self) * readFloat_08ac80ac(self)) {
              if (readWord_08ac76dc() > self->timer818 || member_08ac79d4(self) != 6) {
                if (self->flags1c8 & 0x40000000) {
                    Vec target(0.0f, 0.0f, 0.0f);
                    empty_08ac763c(&self->seekPosition);
                    call_08910218(self, &self->seekPosition);
                    if (!call_0890fcd8(self)) {
                        int direct = call_089b5a20(self, self->routePoint_08910074(), &target);
                        if (call_0890fcd8(self)) {
                            if (!direct)
                                target = self->routeTarget_089105e8();
                            if (vecLength2d_08ac75dc(vecSub_08ac7474(target, member_08ac7670(self))) < readFloat_08ac80ac(self)) {
                                clearWord_0890ff64(self);
                                self->flags1c8 &= ~0x40000000;
                            }
                        }
                    }
                    if (call_0890fcd8(self))
                        call_08910890(self, 0.0f);
                }
                call_0890aa84(self, self->routePoint_08910074(), readFloat_08ac80ac(self));
              }
            } else {
                self->flags1cc |= 0x80;
                setFlag_08ac7a14(self, true);
                writeWord_0890be50(self, 1);
            }
            break;
        }
        case 9:
            if (readWord_08ac8054(self)) {
                if (keepPed(readWord_08ac8054(self)) && readWord_08ac80fc(self) != 2 && readWord_08ac7a0c(self) != 6
                    && playerState()->field908 > 0 && !(self->flags1cc & 0x200)) {
                    assignAction_08acd4bc(self, 3);
                    break;
                }
                if (isInVehicle(self) == true && readWord_08ac7c50(self)) {
                    if (vecLength_08ac75c0(offset) < 20.0f
                        && vecLengthSquared_08ac75f8(member_08ac7930(readWord_08ac7c50(self))) < 0.0004f) {
                        if (!isInVehicle(readWord_08ac8054(self))
                            || (isInVehicle(readWord_08ac8054(self))
                                && call_08b012bc(readWord_08ac7c50(readWord_08ac8054(self)), 0))) {
                            writeByte_08ac7968(&readWord_08ac7c50(self)->autoPilot, 0);
                            writeByte_08ac7960(&readWord_08ac7c50(self)->autoPilot, 0);
                            assignTask_08acd698(self, 0x10, readWord_08ac7c50(self));
                        }
                    } else if ((readWord_08ac7970(readWord_08ac7c50(self)) == self
                                && readSignedbyte_08ac7958(&readWord_08ac7c50(self)->autoPilot) == 0)
                               || readSignedbyte_08ac7958(&readWord_08ac7c50(self)->autoPilot) == 1) {
                        if (!readWord_08ac7c50(self)->doorFlags) {
                            setStatus_08ac7774(readWord_08ac7c50(self), 3);
                            if (readWord_08ac7a0c(self) == 6) {
                                writeByte_08ac7968(&readWord_08ac7c50(self)->autoPilot,
                                                   readFloat_08ac7948(readWord_08ac7c50(self)->handling) * 60.0f
                                                       * (playerTable[currentPlayerIndex].ped->field910 * 0.1f + 0.6f));
                                writeByte_08ac7960(&readWord_08ac7c50(self)->autoPilot, call_08b0e454());
                            } else {
                                writeByte_08ac7968(&readWord_08ac7c50(self)->autoPilot,
                                                   readFloat_08ac7948(readWord_08ac7c50(self)->handling) * 60.0f * 0.8f);
                                writeByte_08ac7960(&readWord_08ac7c50(self)->autoPilot, 2);
                            }
                            writeByte_08ac7950(&readWord_08ac7c50(self)->autoPilot, 2);
                        }
                    }
                    break;
                }
                if (vecLength_08ac75c0(offset) > 50.0f && !(self->flags1cc & 0x200) && !readWord_08ac80cc(self)) {
                    if (!readWord_08ac7c50(self)) {
                        float closestDistance = 15.0f;
                        void* found[8];
                        Vec gap;
                        short count;
                        findInRange_08899758(Vec(member_08ac7670(self)), 50.0f, true, &count, 6, found, false, true, false,
                                             false, false, false);
                        Vehicle* closest = 0;
                        for (short i = 0; i < count; i++) {
                            Vehicle* other = (Vehicle*)found[i];
                            gap = vecSub_08ac7474(member_08ac7670(other), member_08ac7670(self));
                            if (vecLength_08ac75c0(gap) < closestDistance && readWord_08ac7c50(readWord_08ac8054(self)) != other
                                && call_08b01088(other, self) && other->health > 250.0f && field_08ac7794(other) != 5) {
                                closest = other;
                                closestDistance = vecLength_08ac75c0(gap);
                            }
                        }
                        call_08910a24(self, closest);
                        if (readWord_08ac7c50(self)) {
                            writeByte_08ac7968(&readWord_08ac7c50(self)->autoPilot, 0);
                            assignTask_08acd698(self, 0x12, readWord_08ac7c50(self));
                            self->flags1c8 |= 0x4000;
                        } else {
                            if (!call_08ad0530(self)) {
                                int scratch;
                                short blocked;
                                Vec position(member_08ac7670(self));
                                Zone zone;
                                int node = D_08badb40->nearestNode_08976fbc(position, 20.0f, 0, 0, 0, 0, 0, 0);
                                if (node >= 0) {
                                    findInArea_0889a004(D_08badb40->nodes[node].position_08ac78a8(), 10.0f, true, &blocked, 2, 0,
                                                        false, true, true, false, false);
                                    if (blocked == 0) {
                                        readZone(collisionZones, &position, &zone);
                                        int model = call_08b4237c(&zone, &scratch);
                                        Vehicle* spawned = 0;
                                        if (model != -1) {
                                            if (vehicleKind6(model))
                                                spawned = new Bike(model, 1);
                                            else
                                                spawned = new Car(model, 1, 1);
                                        }
                                        if (spawned) {
                                            Vec nodePosition = D_08badb40->nodes[node].position_08ac78ec();
                                            setPosition_08ac7654(spawned, vecAdd_08ac745c(nodePosition, Vec(0.0f, 0.0f, 4.0f)));
                                            setOrientation_08ac7678(spawned, 0.0f, 0.0f, 3.4906585f);
                                            setStatus_08ac7774(spawned, 4);
                                            writeWord_08ac7980(spawned, 1);
                                            addToWorld_08891a2c(spawned);
                                            call_08910a24(self, spawned);
                                            if (readWord_08ac7c50(self)) {
                                                writeByte_08ac7968(&readWord_08ac7c50(self)->autoPilot, 0);
                                                assignTask_08acd698(self, 0x12, readWord_08ac7c50(self));
                                                self->flags1c8 |= 0x4000;
                                            }
                                        }
                                    }
                                }
                            }
                            if (readWord_08ac7c50(self))
                                break;
                        }
                    } else {
                        writeByte_08ac7968(&readWord_08ac7c50(self)->autoPilot, 0);
                        assignTask_08acd698(self, 0x12, readWord_08ac7c50(self));
                        self->flags1c8 |= 0x4000;
                        break;
                    }
                }
            } else {
                applySecond_08909b60(self);
                self->flags1cc |= 0x80;
            }
        case 8:
            if (readWord_08ac7a48(self) == 8 && isInVehicle(self) == true && readWord_08ac7c50(self)) {
                assignTask_08acd698(self, 0x10, readWord_08ac7c50(self));
                break;
            }
            if (!readWord_08ac8054(self) || isDead_08ac79dc(readWord_08ac8054(self))) {
                self->flags1cc |= 0x80;
                applySecond_08909b60(self);
                self->stopLooking(0);
                break;
            }
            if (readWord_08ac8054(self)) {
                int result;
                if (isItemCategoryZero(&self->weapons[self->currentWeapon])) {
                    int shootResult = shoot_088a0920(self, &ownPosition, &targetPosition, &offset);
                    result = shootResult;
                } else {
                    int fightResult = fight_0889f400(self, &ownPosition, &targetPosition, &offset);
                    result = fightResult;
                }
                if (result == 2) {
                    self->stopLooking(0);
                    return;
                }
                if (result == 1) {
                    self->stopLooking(0);
                    break;
                }
            }
            self->stopLooking(0);
            break;
        case 50:
            call_08906484(self, 0x12);
            if (isInVehicle(self)) {
                if (readWord_08ac8054(self) && readWord_08ac8054(self)->standingOn != readWord_08ac7c50(self)) {
                    self->flags1cc |= 0x80;
                    clearTarget_08ac7c60(self);
                    call_08b41608(readWord_08ac7c50(self));
                    writeByte_08ac7950(&readWord_08ac7c50(self)->autoPilot, 2);
                    writeByte_08ac7968(&readWord_08ac7c50(self)->autoPilot,
                                       readFloat_08ac7948(readWord_08ac7c50(self)->handling) * 60.0f);
                    setStatus_08ac7774(readWord_08ac7c50(self), 3);
                } else {
                    assignTask_08acd698(self, 0x10, readWord_08ac7c50(self));
                }
            } else {
                if (!readWord_08ac8054(self) || member_08ac79d4(readWord_08ac8054(self)) == 0x39
                    || member_08ac79d4(readWord_08ac8054(self)) == 0x3a
                    || (self->standingOn && readWord_08ac8054(self)->standingOn
                        && readWord_08ac8054(self)->standingOn != self->standingOn && !isInVehicle(self))) {
                    applySecond_08909b60(self);
                    self->stopLooking(0);
                    if (self->standingOn && entityKind_08ac7728(self->standingOn))
                        assignTask_08acd698(self, 0x12, self->standingOn);
                    break;
                }
                Vehicle* boat = 0;
                if (self->standingOn) {
                    Vehicle* under = self->standingOn;
                    if (field_08ac7764(under) == 2 && (readWord_08ac7978(under) == 1 || readWord_08ac7978(under) == 2))
                        boat = under;
                }
                if (readWord_08ac7a0c(self) == 6) {
                    if (boat) {
                        if (readWord_08ac8054(self) && member_08ac79d4(readWord_08ac8054(self)) == 0x37
                            && readWord_08ac7c50(readWord_08ac8054(self)) == boat) {
                            if (keepPed(readWord_08ac8054(self)))
                                call_08a346b4(self, readWord_08ac8054(self));
                            else
                                assignTask_08acd698(self, 0x12, boat);
                        } else if (readWord_08ac8054(self)) {
                            assignTask_08acd698(self, 9, readWord_08ac8054(self));
                        } else {
                            clearTarget_08ac7c60(self);
                        }
                    } else if (hasFlag_08ac7a38(self)) {
                        call_08909c28(self);
                    }
                } else {
                    if (boat) {
                        const Vec& boatPosition = member_08ac7670(boat);
                        const Vec& boatForward = member_08ac7644(boat);
                        Vec behind = vecSub_08ac7474(boatPosition, vecScale_08ac748c(boatForward, 10.0f));
                        assignPoint_08acdf58(self, 0x19, behind);
                    } else if (readWord_08ac8054(self)) {
                        assignTask_08acd698(self, 11, readWord_08ac8054(self));
                    }
                }
                self->stopLooking(0);
            }
            break;
        case 12:
        case 13:
        case 14:
            if (readWord_08ac8054(self)) {
                float approach = 2.0f;
                if (isInVehicle(readWord_08ac8054(self)))
                    approach = 3.0f;
                if (readWord_08ac7a48(self) == 14)
                    approach = 1.0f;
                float distance = vecLength_08ac75c0(offset);
                if (readWord_08ac76dc() > self->timer818) {
                    if (approach < distance) {
                        call_0890aed8(self, readWord_08ac8054(self), approach);
                        if (distance < 5.0f) {
                            if (self->leader && readWord_08ac7a04(self->leader) != 1 && readWord_08ac7a04(self->leader) != 0) {
                                if (keepPed(self->leader)) {
                                    if (distance < 3.0f || playerState()->fieldC54 < 1.3f)
                                        writeWord_0890be50(self, 2);
                                    else
                                        writeWord_0890be50(self, 4);
                                } else {
                                    writeWord_0890be50(self, readWord_08ac7a04(self->leader));
                                }
                            } else {
                                if (distance > 3.0f)
                                    writeWord_0890be50(self, 4);
                                else
                                    writeWord_0890be50(self, 2);
                            }
                        } else {
                            if (self->leader && readWord_08ac7a04(self->leader) == 5)
                                writeWord_0890be50(self, 5);
                            else
                                writeWord_0890be50(self, 4);
                        }
                    } else {
                        setFlag_08ac7a14(self, true);
                        if (member_08ac79d4(self) != 0x10 && !readWord_08ac79a8(self->stance())) {
                            call_0890905c(self);
                            if (self->lookTarget)
                                removeActorReference(self->lookTarget, &self->lookTarget);
                            self->lookTarget = readWord_08ac8054(self);
                            if (self->lookTarget)
                                addActorReference(self->lookTarget, &self->lookTarget);
                            call_0890932c(self);
                        }
                        if (distance <= 2.0f)
                            writeWord_0890be50(self, 1);
                        else
                            writeWord_0890be50(self, readWord_08ac7a04(readWord_08ac8054(self)));
                        if (readWord_08ac7a48(self) == 14) {
                            say_08860424(self, 0x85);
                            say_08860424(readWord_08ac8054(self), 0x7d);
                            self->timer6c0 = readWord_08ac76dc() + 3000;
                            readWord_08ac8054(self)->timer6c0 = readWord_08ac76dc() + 3000;
                            assignAction_08acd4bc(self, 0x2f);
                            assignAction_08acd4bc(readWord_08ac8054(self), 0x2f);
                            float dx = member_08ac7670(self).x - member_08ac7670(readWord_08ac8054(self)).x;
                            float dy = member_08ac7670(self).y - member_08ac7670(readWord_08ac8054(self)).y;
                            self->wanderDirection = call_08a8efb4(dx, dy);
                            readWord_08ac8054(self)->wanderDirection = call_08a8efb4(-dx, -dy);
                        }
                    }
                    if (readWord_08ac7a48(self) == 13 && readWord_08ac7a04(self) >= 2)
                        writeWord_0890be50(self, 2);
                }
            } else {
                assignAction_08acd4bc(self, 0);
            }
            break;
        case 15: {
            Vec destination;
            if (readWord_08ac8054(self)) {
                destination = self->formationPosition_08ac5124();
                offset = vecSub_08ac7474(destination, ownPosition);
                call_0890aa84(self, Vec(destination), 1.0f);
                if (vecLength_08ac75c0(offset) > 3.0f) {
                    call_0890aa84(self, Vec(destination), 1.0f);
                    writeWord_0890be50(self, 4);
                } else {
                    call_0890aa84(self, Vec(destination), 1.0f);
                    if (readWord_08ac8054(self) && readWord_08ac7a04(readWord_08ac8054(self)) != 1)
                        writeWord_0890be50(self, readWord_08ac7a04(readWord_08ac8054(self)));
                }
            } else {
                assignAction_08acd4bc(self, 0);
            }
            break;
        }
        case 22:
            if (readWord_08ac7c58(self)) {
                if (!readWord_08ac79a8(self->stance())) {
                    float distance = vecLength_08ac75c0(offset);
                    ItemRecord* info = itemRecord(readWord_08ac7940(weapon_08ac79b0(self)));
                    float range = readFloat_08ac77bc(info);
                    self->lookTarget = (Ped*)readWord_08ac7c58(self);
                    if (self->lookTarget)
                        addActorReference(self->lookTarget, &self->lookTarget);
                    call_0891034c(self, readWord_08ac7c58(self));
                    call_0890932c(self);
                    if (!(distance < range))
                        self->flags1cc &= ~0x200;
                    if ((readWord_08ac77b4(info) && readWord_08ac7c58(self)->health <= 0.0f)
                        || readWord_08ac7c58(self)->health <= 250.0f) {
                        applySecond_08909b60(self);
                        setFlag_08ac7a14(self, true);
                        self->flags1cc &= ~0x200;
                    } else if (readWord_08ac76dc() > self->timer6d0 && distance < range) {
                        void* hit;
                        Vehicle* target = readWord_08ac7c58(self);
                        Vec start(0.5f, 0.0f, 0.6f);
                        start = transform_08ac7434(identity_08ac764c(self), start);
                        Vec end;
                        end = member_08ac7670(target);
                        float reach;
                        if (readWord_08ac77b4(info)) {
                            float weaponRange = readFloat_08ac77bc(info);
                            reach = weaponRange;
                        } else {
                            reach = 1.5f;
                        }
                        vecSubFrom_08a931d0(&end, &start);
                        end *= reach / vecLength_08ac75c0(end);
                        vecAddTo_08a931b8(&end, &start);
                        ColPoint point;
                        D_08bb3ce8 = true;
                        lineHit_0889786c(start, end, point, hit, true, true, true, true, false, true, false, false, false);
                        D_08bb3ce8 = false;
                        if (hit == readWord_08ac7c58(self)) {
                            if (member_08ac79d4(self) != 0x11) {
                                writeWord_0890be50(self, 1);
                                self->stopLooking(0);
                                self->flags1cc |= 0x200;
                                call_088e76d4(self, readWord_08ac7c58(self));
                                self->lookAt(readWord_08ac7c58(self));
                                call_0890a5bc(self, randomRange_08ac7830(500, 2000));
                            }
                            if (distance > 10.0f && !(self->flags1cc & 0x200))
                                call_0890a484(self, randomRange_08ac7830(2000, 5000));
                            else
                                call_0890a484(self, randomRange_08ac7830(50, 300));
                        }
                    } else {
                        if (member_08ac79d4(self) != 0x10 && !(self->flags1cc & 0x200)) {
                            if (range > 5.0f) {
                                call_0890aed8(self, readWord_08ac7c58(self), range * 0.25f);
                                writeWord_0890be50(self, 4);
                            } else if (absolute_08ac740c(offset.x) > range || absolute_08ac740c(offset.y) > range
                                       || (offset.z > -1.0f && offset.z < 0.3)) {
                                call_0890aed8(self, readWord_08ac7c58(self), 3.0f);
                                writeWord_0890be50(self, 4);
                            } else {
                                call_0890905c(self);
                            }
                        }
                    }
                    call_08909a64(self, readWord_08ac7c58(self), 0, 0, 0);
                    call_0890932c(self);
                }
            } else {
                applySecond_08909b60(self);
                self->flags1cc |= 0x80;
            }
            break;
        case 33:
            if (!readWord_08ac7c58(self)) {
                float closestDistance = 15.0f;
                void* found[8];
                Vec gap;
                short count;
                findInRange_08899758(Vec(member_08ac7670(self)), 10.0f, true, &count, 6, found, false, true, false, false,
                                     false, false);
                Vehicle* closest = 0;
                for (short i = 0; i < count; i++) {
                    Vehicle* other = (Vehicle*)found[i];
                    if (readWord_08ac7978(other) == 3) {
                        gap = vecSub_08ac7474(member_08ac7670(other), member_08ac7670(self));
                        if (vecLength_08ac75c0(gap) < closestDistance && readWord_08ac7c50(readWord_08ac8054(self)) != other) {
                            closest = other;
                            closestDistance = vecLength_08ac75c0(gap);
                        }
                    }
                }
                if (closest)
                    swapReference_08910ad4(self, closest);
            } else {
                assignTask_08acd698(self, 0x11, readWord_08ac7c58(self));
            }
            break;
        case 46:
            if (readWord_08ac8054(self)) {
                if (!(self->flags1cc & 0x400000))
                    call_088eb074(self, readWord_08ac8054(self), 0);
                if (readWord_08ac7a04(self) == 1 && leaf_08906de4(self)) {
                    call_08909a64(self, readWord_08ac8054(self), 0, 0, 0);
                    call_0890932c(self);
                }
            } else {
                clearTarget_08ac7c60(self);
            }
            break;
        case 37:
            if (readWord_08ac8054(self)) {
                if (keepPed(readWord_08ac8054(self)) || isInVehicle(readWord_08ac8054(self))
                    || readWord_08ac8054(self)->field4e4 <= 0.0f) {
                    clearTarget_08ac7c60(self);
                    return;
                }
                if (readWord_08ac7a04(readWord_08ac8054(self)) >= 3) {
                    clearTarget_08ac7c60(self);
                    return;
                }
                if (readWord_08ac7a48(readWord_08ac8054(self)) == 8 && readWord_08ac8054(readWord_08ac8054(self)) == self) {
                    assignTask_08acd698(self, 10, readWord_08ac8054(self));
                    writeWord_0890be50(self, 5);
                    return;
                }
                if ((member_08ac79d4(readWord_08ac8054(self)) == 9 && call_08910150(self) == self)
                    || (readWord_08ac7a48(readWord_08ac8054(self)) == 10
                        && readWord_08ac8054(readWord_08ac8054(self)) == self)) {
                    clearTarget_08ac7c60(self);
                    call_0890b27c(self, readWord_08ac8054(self), 15000);
                    self->flags1c8 |= 0x40000000;
                    clearWord_0890ff64(self);
                    writeWord_0890be50(self, 2);
                    return;
                }
                float distance = vecLengthSquared_08ac75f8(vecSub_08ac7474(member_08ac7670(readWord_08ac8054(self)), member_08ac7670(self)));
                if (distance > 100.0f) {
                    clearTarget_08ac7c60(self);
                    call_0890a728(self, random16_08ac7810() & 7);
                } else if (distance > 1.4f * 1.4f) {
                    call_0890aed8(self, readWord_08ac8054(self), 1.0f);
                    Anim* walk = call_08908c10(self, self->model, 2);
                    if (walk)
                        writeFloat_08ac770c(walk, 1.3f);
                } else {
                    Anim* anim = call_08908c10(self, self->model, 0x9e);
                    writeFloat_08ac80dc(self, angleBetween_08ac77f0(member_08ac7670(readWord_08ac8054(self)).x,
                                                                    member_08ac7670(readWord_08ac8054(self)).y,
                                                                    member_08ac7670(self).x, member_08ac7670(self).y));
                    if (!anim && call_08906e38(readWord_08ac8054(self))) {
                        if (readWord_08ac7940(weapon_08ac79b0(self)) && readWord_08ac7940(weapon_08ac79b0(self)) != 6)
                            setPair_0890816c(self, 0);
                        anim = call_089088f4(self, self->model, 0, 0x9e, 8.0f);
                        orFlags_08ac76ec(anim, 4);
                        orFlags_08ac76ec(anim, 8);
                    } else if (anim) {
                        if (!testFlags_08ac76fc(anim, 1) || readFloat_08ac7714(anim) / duration_08ac771c(anim) > 0.8f) {
                            anim = call_089088f4(self, self->model, 7, 0xd6, 8.0f);
                            orFlags_08ac76ec(anim, 4);
                            orFlags_08ac76ec(anim, 8);
                            call_089387ac(readWord_08ac8054(self), self);
                            say_08860424(readWord_08ac8054(self), 0x7b);
                            say_08860424(self, 0x79);
                            self->flags1d0 |= 0x40;
                            clearTarget_08ac7c60(self);
                            if (readWord_08ac7a48(readWord_08ac8054(self)) == 8
                                && readWord_08ac8054(readWord_08ac8054(self)) == self) {
                                assignTask_08acd698(self, 10, readWord_08ac8054(self));
                                writeWord_0890be50(self, 5);
                                writeWord_08908e78(self, 5);
                            } else {
                                call_0890b27c(self, readWord_08ac8054(self), 15000);
                                self->flags1c8 |= 0x40000000;
                                clearWord_0890ff64(self);
                                writeWord_0890be50(self, 2);
                                writeWord_08908e78(self, 5);
                            }
                        }
                    }
                }
            } else {
                writeWord_08ac7a50(self, 0);
                clearTarget_08ac7c60(self);
            }
        case 47:
            if (readWord_08ac76dc() > self->timer6c0 && !isInVehicle(self)) {
                self->timer6c0 = 0;
                writeWord_08ac7a50(self, 0);
                call_0890a728(self, self->wanderDirection);
            }
            break;
        default:
            break;
        }

        if ((self->flags1cc & 0x80) || (self->timer6dc && readWord_08ac76dc() > self->timer6dc)) {
            Byte wander = readWord_08ac80fc(self) == 1 && !isInVehicle(self);
            bool restore = true;
            if (wander && readWord_08ac7a48(self) == 8 && member_08ac79d4(self) == 0x11 && readWord_08ac79a8(self->stance())
                && entityKind_08ac773c(readWord_08ac79a8(self->stance())) && !isDead_08ac79dc(readWord_08ac79a8(self->stance()))) {
                restore = false;
                if (self->timer6dc) {
                    self->timer6dc = readWord_08ac76dc() - 1;
                    setTimer_08ac7f30(self, 2000);
                }
            }
            if (restore) {
                restoreObjective_08ac7f64(self);
                if (readWord_08ac76dc() < self->timer6dc || !self->timer6dc)
                    self->timer6dc = readWord_08ac76dc() - 1;
                if (wander) {
                    self->state = 1;
                    call_0890a728(self, random16_08ac7810() % 8);
                } else if (leaf_08906de4(self)) {
                    applyFirst_08a08ae0(self);
                }
                call_08909880(self);
                applySecond_08909b60(self);
            }
        }
}
