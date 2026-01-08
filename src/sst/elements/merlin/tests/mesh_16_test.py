#!/usr/bin/env python

import sst
from sst.merlin.base import *
from sst.merlin.endpoint import *
from sst.merlin.interface import *
from sst.merlin.topology import *
from sst.merlin import targetgen  # 添加这个导入


def customTestMeshOfferedLoad():
    ### 设置 mesh 拓扑
    topo = topoMesh()
    topo.shape = "4x4"
    topo.width = "1x1"  # 修正为 1x1
    topo.local_ports = 1

    # 配置路由器
    router = hr_router()
    router.link_bw = "4GB/s"
    router.flit_size = "8B"
    router.xbar_bw = "6GB/s"
    router.input_latency = "20ns"
    router.output_latency = "20ns"
    router.input_buf_size = "4kB"
    router.output_buf_size = "4kB"
    router.num_vns = 2
    router.xbar_arb = "merlin.xbar_arb_lru"

    topo.router = router
    topo.link_latency = "20ns"

    ### 配置网络接口
    networkif = LinkControl()
    networkif.link_bw = "4GB/s"
    networkif.input_buf_size = "1kB"
    networkif.output_buf_size = "1kB"

    ### 配置 OfferedLoadJob
    ep = OfferedLoadJob(0, 4)
    #ep = OfferedLoadJob(0, 1)
    ep.network_interface = networkif
    ep.offered_load = 1
    ep.message_size = "64B"
    ep.link_bw = "4GB/s"
    ep.warmup_time = "0us"
    ep.collect_time = "40us"
    ep.drain_time = "10us"
    '''ep.warmup_time = "0us"
    ep.collect_time = "32000ps"
    ep.drain_time = "0us"'''
    ep.pattern = targetgen.CustomTarget()
    #ep.pattern = targetgen.UniformTarget()
    ep.min = 0
    ep.max = 1
    #ep.pattern.min = 0
    #ep.pattern.max = 15

    '''ep = TestJob(0, topo.getNumNodes())
    ep.network_interface = networkif'''

    ep.custom_dest = ["[4,1,2]","[2]","[1]","[1]"]
    ep.custom_volume = ["[16,16,16]","[16]","[16]","[0]"]#指数据包数量
    ep.custom_delay = ["[0,0,0]","[1000000]","[0]","[0]"]#指推迟时间，单位为ps
    ep.custom_nextdest = ["[-1,-1,-1]","[-1]","[-1]","[-1]"]#指转发的下一个目标节点，-1表示没有下一个目标节点

    ### 构建系统
    system = System()
    system.setTopology(topo)
    system.allocateNodes(ep, "linear")
    system.build()

    ### 配置统计输出
    '''sst.setStatisticLoadLevel(9)
    sst.setStatisticOutput("sst.statOutputCSV")
    sst.setStatisticOutputOptions({
        "filepath" : "mesh_offered_load_stats.csv",
        "separator" : ", "
    })'''

if __name__ == "__main__":
    customTestMeshOfferedLoad()